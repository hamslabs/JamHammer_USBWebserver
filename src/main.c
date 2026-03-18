/*
 * First-pass Fruit Jam composite firmware:
 * - USB CDC ACM console
 * - USB CDC-ECM network
 * - lwIP HTTP server
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "bsp/board_api.h"
#include "tusb.h"

#include "dhserver.h"
#include "dnserver.h"
#include "httpd.h"
#include "lwip/etharp.h"
#include "lwip/init.h"
#include "lwip/netif.h"
#include "lwip/pbuf.h"
#include "lwip/timeouts.h"
#include "lwip/sys.h"

#define INIT_IP4(a, b, c, d) { PP_HTONL(LWIP_MAKEU32(a, b, c, d)) }

enum {
  BLINK_NOT_MOUNTED = 250,
  BLINK_MOUNTED = 1000,
  BLINK_SUSPENDED = 2500,
};

static uint32_t blink_interval_ms = BLINK_NOT_MOUNTED;
static struct netif netif_data;
static char cdc_log_buffer[1024];
static size_t cdc_log_len = 0;
static size_t cdc_log_sent = 0;

uint8_t tud_network_mac_address[6] = {0x02, 0x46, 0x72, 0x75, 0x69, 0x01};

static const ip4_addr_t ipaddr = INIT_IP4(192, 168, 7, 1);
static const ip4_addr_t netmask = INIT_IP4(255, 255, 255, 0);
static const ip4_addr_t gateway = INIT_IP4(0, 0, 0, 0);

static dhcp_entry_t entries[] = {
  {{0}, INIT_IP4(192, 168, 7, 2), 24 * 60 * 60},
  {{0}, INIT_IP4(192, 168, 7, 3), 24 * 60 * 60},
  {{0}, INIT_IP4(192, 168, 7, 4), 24 * 60 * 60},
};

static const dhcp_config_t dhcp_config = {
  .router = INIT_IP4(0, 0, 0, 0),
  .port = 67,
  .dns = INIT_IP4(192, 168, 7, 1),
  "usb",
  TU_ARRAY_SIZE(entries),
  entries,
};

static void cdc_log(const char *message) {
  size_t remaining = sizeof(cdc_log_buffer) - cdc_log_len;
  size_t msg_len = strlen(message);

  if (remaining > 1u) {
    size_t copy_len = msg_len;
    if (copy_len >= remaining) {
      copy_len = remaining - 1u;
    }
    memcpy(cdc_log_buffer + cdc_log_len, message, copy_len);
    cdc_log_len += copy_len;
    cdc_log_buffer[cdc_log_len] = '\0';
  }

  if (tud_cdc_connected() && cdc_log_sent < cdc_log_len) {
    tud_cdc_write(cdc_log_buffer + cdc_log_sent, cdc_log_len - cdc_log_sent);
    tud_cdc_write_flush();
    cdc_log_sent = cdc_log_len;
  }
}

static err_t linkoutput_fn(struct netif *netif, struct pbuf *p) {
  (void) netif;

  for (;;) {
    if (!tud_ready()) {
      return ERR_USE;
    }

    if (tud_network_can_xmit(p->tot_len)) {
      tud_network_xmit(p, 0);
      return ERR_OK;
    }

    tud_task();
  }
}

static err_t ip4_output_fn(struct netif *netif, struct pbuf *p, const ip4_addr_t *addr) {
  return etharp_output(netif, p, addr);
}

static err_t netif_init_cb(struct netif *netif) {
  LWIP_ASSERT("netif != NULL", netif != NULL);

  netif->mtu = CFG_TUD_NET_MTU;
  netif->flags = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_LINK_UP | NETIF_FLAG_UP;
  netif->name[0] = 'U';
  netif->name[1] = 'N';
  netif->linkoutput = linkoutput_fn;
  netif->output = ip4_output_fn;
  return ERR_OK;
}

static void usbnet_link_callback(struct netif *netif) {
  tud_network_link_state(BOARD_TUD_RHPORT, netif_is_link_up(netif));
}

static void init_lwip(void) {
  struct netif *netif = &netif_data;

  lwip_init();

  netif->hwaddr_len = sizeof(tud_network_mac_address);
  memcpy(netif->hwaddr, tud_network_mac_address, sizeof(tud_network_mac_address));
  netif->hwaddr[5] ^= 0x01;

  netif = netif_add(netif, &ipaddr, &netmask, &gateway, NULL, netif_init_cb, ethernet_input);
  netif_set_default(netif);
  netif_set_link_callback(netif, usbnet_link_callback);
  netif_set_link_up(netif);
  cdc_log("lwIP initialized at 192.168.7.1\r\n");
}

static bool dns_query_proc(const char *name, ip4_addr_t *addr) {
  if (strcmp(name, "fruitjam.usb") == 0 || strcmp(name, "tiny.usb") == 0) {
    *addr = ipaddr;
    return true;
  }

  return false;
}

bool tud_network_recv_cb(const uint8_t *src, uint16_t size) {
  struct netif *netif = &netif_data;

  if (size != 0u) {
    struct pbuf *p = pbuf_alloc(PBUF_RAW, size, PBUF_POOL);
    if (p == NULL) {
      cdc_log("pbuf alloc failed\r\n");
      return false;
    }

    pbuf_take(p, src, size);
    if (netif->input(p, netif) != ERR_OK) {
      pbuf_free(p);
    }
    tud_network_recv_renew();
  }

  return true;
}

uint16_t tud_network_xmit_cb(uint8_t *dst, void *ref, uint16_t arg) {
  struct pbuf *p = (struct pbuf *) ref;
  (void) arg;
  return pbuf_copy_partial(p, dst, p->tot_len, 0);
}

static void led_blinking_task(void) {
  static uint32_t start_ms = 0;
  static bool led_state = false;

  if (tusb_time_millis_api() - start_ms < blink_interval_ms) {
    return;
  }

  start_ms += blink_interval_ms;
  board_led_write(led_state);
  led_state = !led_state;
}

static void cdc_task(void) {
  if (tud_cdc_connected() && cdc_log_sent < cdc_log_len) {
    tud_cdc_write(cdc_log_buffer + cdc_log_sent, cdc_log_len - cdc_log_sent);
    tud_cdc_write_flush();
    cdc_log_sent = cdc_log_len;
  }

  if (tud_cdc_available()) {
    char buf[64];
    uint32_t count = tud_cdc_read(buf, sizeof(buf));
    tud_cdc_write(buf, count);
    tud_cdc_write_flush();
  }
}

int main(void) {
  board_init();
  cdc_log("board_init complete\r\n");

  tusb_rhport_init_t dev_init = {
    .role = TUSB_ROLE_DEVICE,
    .speed = TUSB_SPEED_AUTO,
  };
  tusb_init(BOARD_TUD_RHPORT, &dev_init);
  cdc_log("TinyUSB initialized\r\n");

  board_init_after_tusb();
  cdc_log("board_init_after_tusb complete\r\n");

  init_lwip();
  while (!netif_is_up(&netif_data)) {
  }
  cdc_log("network interface marked up\r\n");
  while (dhserv_init(&dhcp_config) != ERR_OK) {
  }
  cdc_log("DHCP server initialized\r\n");
  while (dnserv_init(IP_ADDR_ANY, 53, dns_query_proc) != ERR_OK) {
  }
  cdc_log("DNS server initialized\r\n");
  httpd_init();
  cdc_log("HTTP server initialized\r\n");
  cdc_log("Fruit Jam composite web bring-up complete\r\n");

  while (1) {
    tud_task();
    sys_check_timeouts();
    led_blinking_task();
    cdc_task();
  }
}

void tud_mount_cb(void) {
  blink_interval_ms = BLINK_MOUNTED;
  cdc_log("USB mounted\r\n");
}

void tud_umount_cb(void) {
  blink_interval_ms = BLINK_NOT_MOUNTED;
}

void tud_suspend_cb(bool remote_wakeup_en) {
  (void) remote_wakeup_en;
  blink_interval_ms = BLINK_SUSPENDED;
}

void tud_resume_cb(void) {
  blink_interval_ms = tud_mounted() ? BLINK_MOUNTED : BLINK_NOT_MOUNTED;
}

sys_prot_t sys_arch_protect(void) {
  return 0;
}

void sys_arch_unprotect(sys_prot_t pval) {
  (void) pval;
}

uint32_t sys_now(void) {
  return tusb_time_millis_api();
}
