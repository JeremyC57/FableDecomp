#include <stdio.h>
#include <math.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsStandard.h"
const float DELTA_NOTIONAL_ZERO = 0.0001f;
struct Access : CTCPhysicsStandard {
    using CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement;
};
int main()
{
    const float speeds[] = {-5.0f,0,0.00009f,0.0001f,0.00011f,0.07f,0.14999998f,
                             0.15f,0.15000002f,0.2f,0.33f,0.8f,7.2f,41.41f};
    const float values[] = {-31.0f,-1.3f,0.0f,0.25f,19.0f};
    unsigned long storage[(sizeof(Access)+3)/4]={0};
    Access* subject = reinterpret_cast<Access*>(storage);
    unsigned cases = 0;
    for (unsigned a=0;a<sizeof(speeds)/sizeof(*speeds);++a)
        for (long taken=-2;taken<7;++taken)
            for (unsigned i=0;i<5;++i) {
                float s=speeds[a];
                C3DVector v; v.X=values[i];v.Y=values[(i+1)%5];v.Z=values[(i+2)%5];
                double mul=s>0.15f ? double(0.15f)/double(s) : 1.0;
                long count=-55;
                long expected=s>0.15f ? long(double(s)/double(0.15f)-taken) : long(taken==0 && s>DELTA_NOTIONAL_ZERO);
                subject->CalculateNoStepsForStepBasedMovement(s,v,count,taken);
                if(count!=expected || fabs(v.X-values[i]*mul)>0.00001 ||
                    fabs(v.Y-values[(i+1)%5]*mul)>0.00001 || fabs(v.Z-values[(i+2)%5]*mul)>0.00001) {
                    printf("case %u speed=%.8f taken=%ld count=%ld expected=%ld\n",cases,s,taken,count,expected);return 1;
                }
                ++cases;
            }
    printf("%u cases\n008e52f0_TEST PASS\n",cases);
    return 0;
}
