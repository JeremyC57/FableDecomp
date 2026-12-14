#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

#include <stdio.h>
#include <string.h>
union Image { unsigned long align; unsigned char bytes[sizeof(CSoundPlayParameters)]; };
int main() {
    Image image,expected;
    CSoundPlayParameters* p=reinterpret_cast<CSoundPlayParameters*>(image.bytes);
    for (unsigned int n=0; n<65536; ++n) {
        memset(image.bytes,n^0xa5,sizeof image.bytes);
        expected=image;
        bool input=(n & 256)!=0;
        expected.bytes[2]=(unsigned char)((expected.bytes[2]&0xfe) | (input ? 1 : 0));
        p->SetInterruptable(input);
        if (memcmp(&image,&expected,sizeof image)) return 1;
    }
    puts("00c1bc10_TEST PASS 65536 full records");
    return 0;
}
