/*
 * Composite USB descriptors for:
 * - CDC ACM serial console
 * - CDC-ECM network interface
 *
 * This is intentionally biased toward macOS bring-up by exposing ECM.
 */

#include <string.h>

#include "bsp/board_api.h"
#include "class/net/net_device.h"
#include "tusb.h"

#define USB_VID 0xCafe
#define USB_BCD 0x0200

#define PID_MAP(itf, n) ((CFG_TUD_##itf) ? (1u << (n)) : 0u)
#define USB_PID (0x4000 | PID_MAP(CDC, 0) | PID_MAP(ECM_RNDIS, 5))

enum {
  ITF_NUM_CDC = 0,
  ITF_NUM_CDC_DATA,
  ITF_NUM_NET,
  ITF_NUM_NET_DATA,
  ITF_NUM_TOTAL
};

enum {
  STRID_LANGID = 0,
  STRID_MANUFACTURER,
  STRID_PRODUCT,
  STRID_SERIAL,
  STRID_CDC,
  STRID_NET,
  STRID_MAC,
  STRID_COUNT
};

#define EPNUM_CDC_NOTIF 0x81
#define EPNUM_CDC_OUT   0x02
#define EPNUM_CDC_IN    0x82
#define EPNUM_NET_NOTIF 0x83
#define EPNUM_NET_OUT   0x04
#define EPNUM_NET_IN    0x84

#define CONFIG_TOTAL_LEN (TUD_CONFIG_DESC_LEN + TUD_CDC_DESC_LEN + TUD_CDC_ECM_DESC_LEN)

static const tusb_desc_device_t desc_device = {
  .bLength            = sizeof(tusb_desc_device_t),
  .bDescriptorType    = TUSB_DESC_DEVICE,
  .bcdUSB             = USB_BCD,
  .bDeviceClass       = TUSB_CLASS_MISC,
  .bDeviceSubClass    = MISC_SUBCLASS_COMMON,
  .bDeviceProtocol    = MISC_PROTOCOL_IAD,
  .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,
  .idVendor           = USB_VID,
  .idProduct          = USB_PID,
  .bcdDevice          = 0x0100,
  .iManufacturer      = STRID_MANUFACTURER,
  .iProduct           = STRID_PRODUCT,
  .iSerialNumber      = STRID_SERIAL,
  .bNumConfigurations = 1
};

const uint8_t *tud_descriptor_device_cb(void) {
  return (const uint8_t *) &desc_device;
}

static const uint8_t desc_configuration[] = {
  TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN, 0, 100),
  TUD_CDC_DESCRIPTOR(
      ITF_NUM_CDC, STRID_CDC, EPNUM_CDC_NOTIF, 16, EPNUM_CDC_OUT, EPNUM_CDC_IN, CFG_TUD_CDC_RX_EPSIZE),
  TUD_CDC_ECM_DESCRIPTOR(
      ITF_NUM_NET, STRID_NET, STRID_MAC, EPNUM_NET_NOTIF, 64, EPNUM_NET_OUT, EPNUM_NET_IN,
      CFG_TUD_NET_ENDPOINT_SIZE, CFG_TUD_NET_MTU),
};

const uint8_t *tud_descriptor_configuration_cb(uint8_t index) {
  (void) index;
  return desc_configuration;
}

static const char *string_desc_arr[STRID_COUNT] = {
  [STRID_LANGID]       = (const char[]) {0x09, 0x04},
  [STRID_MANUFACTURER] = "George Hampton",
  [STRID_PRODUCT]      = "Fruit Jam USB Composite Web",
  [STRID_SERIAL]       = NULL,
  [STRID_CDC]          = "Fruit Jam Console",
  [STRID_NET]          = "Fruit Jam ECM Network",
  [STRID_MAC]          = NULL,
};

static uint16_t desc_str[32 + 1];

const uint16_t *tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
  (void) langid;
  uint8_t chr_count = 0;

  switch (index) {
    case STRID_LANGID:
      memcpy(&desc_str[1], string_desc_arr[STRID_LANGID], 2);
      chr_count = 1;
      break;

    case STRID_SERIAL:
      chr_count = (uint8_t) board_usb_get_serial(desc_str + 1, 32);
      break;

    case STRID_MAC:
      for (uint8_t i = 0; i < sizeof(tud_network_mac_address); i++) {
        desc_str[1 + chr_count++] = "0123456789ABCDEF"[(tud_network_mac_address[i] >> 4) & 0x0f];
        desc_str[1 + chr_count++] = "0123456789ABCDEF"[tud_network_mac_address[i] & 0x0f];
      }
      break;

    default: {
      if (index >= STRID_COUNT) {
        return NULL;
      }

      const char *str = string_desc_arr[index];
      size_t max_count = TU_ARRAY_SIZE(desc_str) - 1;
      chr_count = (uint8_t) strlen(str);
      if (chr_count > max_count) {
        chr_count = (uint8_t) max_count;
      }

      for (uint8_t i = 0; i < chr_count; i++) {
        desc_str[1 + i] = str[i];
      }
      break;
    }
  }

  desc_str[0] = (uint16_t) ((TUSB_DESC_STRING << 8) | (2 * chr_count + 2));
  return desc_str;
}
