#define FABLE_TEST_LINK_SUBJECT
#include "00805920.cpp"
#include <stdio.h>
#include <string.h>
int main()
{
    unsigned long memory[sizeof(NPlayerTargeting::CTargetPoint)/4];
    memset(memory, 0, sizeof memory);
    NPlayerTargeting::CTargetPoint& point=*reinterpret_cast<NPlayerTargeting::CTargetPoint*>(memory);
    unsigned count=0;
    C3DVector origin(0.75f,-1.5f,0.5f);
    for (int r=-5;r<=5;++r) {
        CTargetPointFilter_FurtherFromPosThan further(origin,float(r));
        for (int x=-5;x<=5;++x) for (int y=-5;y<=5;++y) for (int z=-5;z<=5;++z) {
            point.TargetingPosition=C3DVector(origin.X+x,origin.Y+y,origin.Z+z);
            if (further(point)!=(x*x+y*y+z*z>r*r)) return 1;
            ++count;
        }
    }
    printf("%u integer lattice checks\n",count);
    puts("00805920_TEST PASS");
    return 0;
}
