#include <string.h>

#include "lwip/apps/fs.h"

static const char index_html[] =
    "HTTP/1.0 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "\r\n"
    "<!doctype html>\n"
    "<html><head><meta charset=\"utf-8\"><title>Fruit Jam USB Web</title>"
    "<style>body{font-family:ui-monospace,Menlo,monospace;max-width:50rem;margin:2rem auto;padding:0 1rem;"
    "background:#f7f7f2;color:#171717}code{background:#ece7da;padding:.15rem .35rem;border-radius:.25rem}"
    "section{border:1px solid #d8d0bf;border-radius:.75rem;padding:1rem 1.25rem;background:#fffdf8}"
    "h1{margin-top:0}</style></head><body>"
    "<section><h1>Fruit Jam USB Composite Web</h1>"
    "<p>The RP2350 is serving this page over CDC-ECM USB networking.</p>"
    "<p>Device address: <code>192.168.7.1</code></p>"
    "<p>Host address: <code>192.168.7.2</code></p>"
    "<p>Serial console: connect to the new <code>/dev/cu.usbmodem*</code> device to inspect retained boot logs.</p>"
    "<p>Status text: <a href=\"/status.txt\">/status.txt</a></p>"
    "</section></body></html>\r\n";

static const char status_txt[] =
    "fruitjam_usb_composite_web=ok\r\n"
    "usb_ecm_ip=192.168.7.1\r\n"
    "dhcp_pool_start=192.168.7.2\r\n"
    "cdc_console=enabled\r\n";

int fs_open_custom(struct fs_file *file, const char *name) {
  if ((file == NULL) || (name == NULL)) {
    return 0;
  }

  if ((strcmp(name, "/") == 0) || (strcmp(name, "/index.html") == 0)) {
    file->data = index_html;
    file->len = (int) (sizeof(index_html) - 1u);
    file->index = file->len;
    file->flags = FS_FILE_FLAGS_HEADER_INCLUDED | FS_FILE_FLAGS_HEADER_PERSISTENT;
    return 1;
  }

  if (strcmp(name, "/status.txt") == 0) {
    file->data = status_txt;
    file->len = (int) (sizeof(status_txt) - 1u);
    file->index = file->len;
    file->flags = FS_FILE_FLAGS_HEADER_INCLUDED | FS_FILE_FLAGS_HEADER_PERSISTENT;
    return 1;
  }

  return 0;
}

void fs_close_custom(struct fs_file *file) {
  (void) file;
}
