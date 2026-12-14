#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

int main() {
    for (int i=-64;i<64;++i) {
        for (int j=-64;j<64;++j) {
            float a=i*0.125f, b=j*32.5f;
            CFloatPair range(a,b);
            if (range.X!=a || range.Y!=b) return 1;
        }
    }
    puts("00c1bd20_TEST PASS (16384 pairs)");
    return 0;
}
