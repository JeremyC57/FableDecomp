#define FABLE_TEST_LINK_SUBJECT
#include <math.h>
#include <stdio.h>
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_FASTBUILD
#include "engine/C3DVector.h"
#include "engine/C3DBoundingSphere.h"



static bool close(float a,float b)
{
    return fabs(double(a)-b)<0.00002*(1+fabs(double(b)));
}
static int run(const C3DVector* points,int count)
{
    float lo[3]={0,0,0}, hi[3]={0,0,0};
    for(int i=0;i<count;++i) {
        float c[3]={points[i].X,points[i].Y,points[i].Z};
        for(int j=0;j<3;++j) {
            if(c[j]<lo[j])lo[j]=c[j];
            if(c[j]>hi[j])hi[j]=c[j];
        }
    }
    C3DVector center((lo[0]+hi[0])/2,(lo[1]+hi[1])/2,(lo[2]+hi[2])/2);
    double max_d=0;
    for(int i=0;i<count;++i) {
        double x=points[i].X-center.X, y=points[i].Y-center.Y, z=points[i].Z-center.Z;
        double r=x*x+y*y+z*z;
        if(r>max_d)max_d=r;
    }
    C3DBoundingSphere result; result.Center=C3DVector(17,18,19); result.Radius=-7;
    result.FastBuildFromPoints(points,count);
    return close(result.Center.X,center.X) && close(result.Center.Y,center.Y) &&
           close(result.Center.Z,center.Z) && close(result.Radius,(float)sqrt(max_d)) ? 0 : 1;
}
int main()
{
    int failures=run(0,0);
    for (int pattern=0;pattern<4;++pattern) {
        C3DVector points[13];
        for(int i=0;i<13;++i) {
            float x=(float)(i%5)+1, y=(float)(i%3)+0.25f, z=(float)(12-i)*0.5f;
            if(pattern==1){x=-x; y=-y; z=-z;}
            if(pattern==2){x=i%2 ? -x:x; z=i%3 ? -z:z;}
            if(pattern==3){x=7; y=-2; z=3;}
            points[i]=C3DVector(x,y,z);
        }
        for(int n=1;n<=13;++n) failures+=run(points,n);
    }
    C3DVector duplicates[17];
    for(int j=0;j<17;++j) duplicates[j]=C3DVector(-7,0,7);
    failures+=run(duplicates,17);
    if(failures){printf("%d sphere failures\n",failures);return 1;}
    puts("54 sphere inputs"); puts("00add690_TEST PASS");return 0;
}
