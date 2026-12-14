#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"
#include <stdio.h>
#include <string.h>

// Keep both reciprocal constants at their stored precision. The x87 compares
// the sum before rounding it back to float.
static double boundary(long hm)
{
    float hourScale = 1.0f / 24.0f;
    double hour = hourScale;
    float minuteScale = 1.0f / 60.0f;
    double minute = minuteScale;
    return (hm / 100) * hour + (hm % 100) * minute * hour;
}
int main()
{
    union { double alignment; unsigned char data[sizeof(CGameTimeManager)]; } image;
    memset(&image,0,sizeof(image));
    const CGameTimeManager& game = *reinterpret_cast<const CGameTimeManager*>(image.data);
    const long times[] = {-145,0,1,30,100,559,600,900,1159,1200,1300,1759,1800,2359,2400,2610};
    for (int i=0;i<16;++i) {
        for (int j=0;j<16;++j) {
            const double begin = boundary(times[i]);
            const double end = boundary(times[j]);
            for (int tick=-2;tick<=258;++tick) {
                float village = tick / 256.0f;
                float other = 1.0f - village;
                memcpy(image.data + 8,&other,sizeof(other));
                memcpy(image.data + 28,&village,sizeof(village));
                bool early = village < end;
                bool late = village >= begin;
                bool expected = i<j ? early && late :
                    (late && village < 1.0f) || (village >= 0.0f && early);
                if (game.IsVillageTimeBetween(times[i],times[j]) != expected) {
                    printf("%ld %ld %d %.12f %.12f %d\n",times[i],times[j],tick,begin,end,expected);
                    return 1;
                }
            }
        }
    }
    puts("006bb4a0_TEST PASS");
    return 0;
}
