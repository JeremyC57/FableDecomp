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
    for (long n=0; n<65536; ++n) {
        memset(image.bytes,n^0xa5,sizeof image.bytes);
        expected=image;
        float input=(n-32768)/256.0f;
        long packed=((n-32768)*65535L)/256L;
        memcpy(expected.bytes+14,&packed,2);
        p->SetProbability(input);
        if (memcmp(image.bytes,expected.bytes,sizeof image.bytes)) return 1;
    }
    puts("00c1bc70_TEST PASS 65536 full records");
    return 0;
}
