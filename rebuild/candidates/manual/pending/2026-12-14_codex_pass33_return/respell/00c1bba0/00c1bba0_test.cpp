#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

#include <stdio.h>
#include <string.h>
union Image { unsigned long align; unsigned char bytes[sizeof(CSoundPlayParameters)]; };

static unsigned calls;
static float received;
static long packed;
inline long __stdcall EncodeFixed16(float distance) {
    ++calls;
    received=distance;
    return packed;
}

int main() {
    Image image,expected;
    CSoundPlayParameters* p=reinterpret_cast<CSoundPlayParameters*>(image.bytes);
    for (long n=0; n<65536; ++n) {
        memset(image.bytes,n^0xa5,sizeof image.bytes);
        expected=image;
        float input=(n-32768)/256.0f;
        if (n==0 && EncodeFixed16(0.0f)!=0) return 3;
        calls=0;
        packed=0x5a5a0000L+n;
        received=500;
        memcpy(expected.bytes+18,&packed,2);
        p->SetMaxDist(input);
        if (calls!=1 || received!=input) return 2;
        if (memcmp(image.bytes,expected.bytes,sizeof image.bytes)) return 1;
    }
    puts("00c1bba0_TEST PASS 65536 full records");
    return 0;
}
