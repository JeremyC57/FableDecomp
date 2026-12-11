#ifdef FABLE_TEST_SOURCE_SUBJECT
#include "../src/compiled/00/a5/C2DLineF_GetPointOnLine_00a571a0.cpp"
#else
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DLINEF_POINT_ON_LINE_PASS24
#include "engine/C2DLineF.h"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static bool near(float actual,double expected) { return fabs(actual-expected) < .00005*(1+fabs(expected)); }
static unsigned seed;
static void check(bool ok,int line) { if(!ok) { fprintf(stderr,"seed %u line %d\n",seed,line); exit(1); } }
#define require(x) check((x),__LINE__)
int main() {
    unsigned paths[5]={0};
    for (unsigned i=0;i<32768;++i) {
        seed=i;
        C2DLineF line;
        line.Point1=C2DVector(int(i%23)-11,(int(i%33)-16)*.5f);
        float dx=(int(i%11)-5)*.5f,dy=(int(i%13)-6)*.25f;
        if(i%19==0) dx=dy=0;
        if(i%17==0) { dx=3;dy=4; }
        line.Point2=C2DVector(line.Point1.X+dx,line.Point1.Y+dy);
        float ox=(int((i*19)%37)-18)*.25f,oy=(int((i*23)%31)-15)*.125f;
        float radius=(int(i%13)-3)*.25f;
        if(i%17==0) { ox=3; oy=4; radius=i%2?0.0f:2.5f; }
        // Use exact axis-perpendicular inputs for the half-plane boundary.
        // A small offset avoids cancellation-dependent signs on oblique lines.
        if (dx*ox!=0 && dx*ox+dy*oy==0) ox+=.03125f;
        C2DVector point(line.Point1.X+ox,line.Point1.Y+oy),out(123,456),infinite(789,321);
        bool start=true; bool* ps=(i&2)?&start:0;
        C2DVector* pi=(i&1)?&infinite:0;
        double length=sqrt(double(dx)*dx+double(dy)*dy),dot=length ? (ox*dx+oy*dy)/length : 0;
        double px=line.Point1.X,py=line.Point1.Y,ix=px,iy=py,dist=0;
        unsigned path;
        if(!length) path=0;
        else {
            double t=dot;
            if (length<radius*2) {t=length*.5;dist=radius-length;path=1;}
            else if(dot<radius) {t=radius;dist=radius-dot;path=2;}
            else if(dot>length-radius) {t=length-radius;dist=dot-(length+radius);path=3;}
            else path=4;
            px+=dx*t/length; py+=dy*t/length;
            ix+=dx*dot/length; iy+=dy*dot/length;
        }
        float actual=line.GetPointOnLine(point,out,radius,pi,ps);
        if(!near(actual,dist)) fprintf(stderr,"actual=%g expected=%g dot=%g length=%g radius=%g path=%u\n",actual,dist,dot,length,radius,path);
        require(near(actual,dist) && near(out.X,px) && near(out.Y,py));
        require(pi ? near(infinite.X,ix) && near(infinite.Y,iy) : infinite.X==789 && infinite.Y==321);
        require(ps ? start==(dot<0) : start);
        ++paths[path];
    }
    for(unsigned k=0;k<5;++k) require(paths[k]!=0);
    printf("%u degenerate, %u wide radius, %u before, %u after, %u interior\n",paths[0],paths[1],paths[2],paths[3],paths[4]);
    puts("00a571a0_TEST PASS");return 0;
}