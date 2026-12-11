#ifdef FABLE_TEST_LINK_SUBJECT
#include <stddef.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CInputEvent.h"
#else
#include "../../respell/00a043a0/00a043a0.cpp"
#endif
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
static unsigned cases,small,clampX,clampY;
static double limit(double n) { return n < -1 ? -1 : n > 1 ? 1 : n; }
static void require(bool ok) { if(!ok) { fprintf(stderr,"case %u failed\n",cases);exit(1); } }
static C2DVector call(float x,float y) {
    unsigned event[sizeof(CInputEvent)/4];
    memset(event,0,sizeof(event));
    memcpy(event,&x,sizeof(x));memcpy(event+1,&y,sizeof(y));
    return reinterpret_cast<const CInputEvent*>(event)->GetJoystickPosition();
}
static void check(float x,float y) {
    C2DVector actual=call(x,y);
    ++cases;
    double r2=double(x)*x+double(y)*y;
    if(sqrt(r2)<DELTA_NOTIONAL_ZERO) {++small;require(!memcmp(&x,&actual.X,4) && !memcmp(&y,&actual.Y,4));return;}
    double sin2=2.0*x*y/r2;
    double expansion=1.0+(sqrt(2.0)-1.0)*sin2*sin2;
    double horizontal=x*expansion,vertical=y*expansion;
    if(fabs(horizontal)>1) ++clampX;
    if(fabs(vertical)>1) ++clampY;
    require(fabs(actual.X-limit(horizontal))<.00045 && fabs(actual.Y-limit(vertical))<.00045);
}
int main() {
    for(int x=-96;x<=96;++x)
        for(int y=-96;y<=96;++y) check(x/64.0f,y/64.0f);
    float values[]={-0.000101f,-0.0001f,-0.000099f,-0.0f,0.0f,0.000099f,0.0001f,0.000101f};
    for(unsigned i=0;i<8;++i) for(unsigned j=0;j<8;++j)check(values[i],values[j]);
    unsigned nanBits=0x7fc00123;float n;memcpy(&n,&nanBits,4);
    C2DVector unordered=call(n,.5f);require(_isnan(unordered.X) && _isnan(unordered.Y));
    require(small && clampX && clampY);
    printf("%u samples, %u below the radial cutoff, %u X limits, %u Y limits, one unordered input\n",cases,small,clampX,clampY);
    puts("00a04200_TEST PASS");return 0;
}
