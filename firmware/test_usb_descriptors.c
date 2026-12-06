#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#define INSTANCE_DESCRIPTORS
#include "usb_config.h"
static void check_string(const struct usb_string_descriptor_struct *s,const char *text)
{
    unsigned n=0;while(text[n]){assert(s->wString[n]==(uint8_t)text[n]);++n;}
    assert(s->bLength==2+2*n && s->bDescriptorType==3);
}
int main(void)
{
    assert(device_descriptor[8]==9 && device_descriptor[9]==0x12);
    assert(device_descriptor[10]==3 && device_descriptor[11]==0xe0);
    assert(device_descriptor[12]==2 && device_descriptor[13]==0);
    assert(device_descriptor[14]==1 && device_descriptor[15]==2 && device_descriptor[16]==3);
    assert(device_descriptor[7]==8 && device_descriptor[17]==1 && ENDPOINTS==3);
    check_string(&string1,"and8492-bit");check_string(&string2,"PDC mini 1");check_string(&string3,"000");
    assert(config_descriptor[2]+256u*config_descriptor[3]==sizeof(config_descriptor));
    unsigned interfaces=0,jacks=0,endpoints=0;
    for(unsigned pos=0;pos<sizeof(config_descriptor);) {
        const uint8_t *d=config_descriptor+pos;assert(d[0]>=2 && pos+d[0]<=sizeof(config_descriptor));
        if(d[1]==4){++interfaces;assert(d[8]==2);}
        if(d[1]==0x24 && (d[2]==2 || d[2]==3)){++jacks;assert(d[d[0]-1]==2);}
        if(d[1]==5){++endpoints;assert(d[2]==1 || d[2]==0x81);assert(d[3]==3 && d[4]==8 && d[5]==0);}
        pos+=d[0];
    }
    assert(interfaces==2 && jacks==4 && endpoints==2 && config_descriptor[4]==2);
    assert(DESCRIPTOR_LIST_ENTRIES==6);
    assert(descriptor_list[3].length==string1.bLength && descriptor_list[4].length==string2.bLength && descriptor_list[5].length==string3.bLength);
    puts("PASS: product/manufacturer/serial UTF-16 strings, descriptor lengths/references, both interfaces/four jacks named, original VID/PID/revision/endpoints");
}
