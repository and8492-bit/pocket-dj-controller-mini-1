#ifndef HOST_RV003USB_H
#define HOST_RV003USB_H
#include <stdint.h>
#include <string.h>
struct usb_endpoint { uint32_t count; uint8_t toggle_in, toggle_out; };
struct rv003usb_internal { struct usb_endpoint eps[3]; };
struct usb_urb { uint32_t wRequestTypeLSBRequestMSB, lValueLSBIndexMSB, wLength; };
static struct rv003usb_internal rv003usb_internal_data;
static uint8_t sent_bytes[8], sent_len;
static unsigned usb_sends, empty_sends;
static inline void usb_setup(void) { }
static inline void usb_send_data(const void *data, int len, int unused, uint32_t token)
{
    (void)unused; (void)token;
    memcpy(sent_bytes, data, (size_t)len); sent_len = (uint8_t)len; ++usb_sends;
}
static inline void usb_send_empty(uint32_t token) { (void)token; ++empty_sends; sent_len = 0; }
#define LogUEvent(...) ((void)0)
#endif
