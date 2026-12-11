#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME
#if !defined(FABLE_TEST_LINK_SUBJECT) && !defined(FABLE_RAMP_PORT)
#include "00c0b570.cpp"
#else
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/CFader.h"
#endif
#ifndef FABLE_RAMP_CTOR_DEFINED
struct CInterpolatedFloat : CRampedParam {
    CInterpolatedFloat(float target,float time);
    void SetTarget(float target,float time);
};
#endif
float g_fMatrixInverseEpsilon=1.0e-10f;
static unsigned long checks,errors,caseNo;
static void checkAt(bool ok, int line) {
    ++checks;
    if (!ok) {
        if (errors<5) printf("case %lu line %d\n",caseNo,line);
        ++errors;
    }
}
#define CHECK(x) checkAt((x),__LINE__)
static bool close(double actual,double expected) {
    return fabs(actual-expected)<=2.0e-4*(1.0+fabs(expected));
}
static float wrap(float x) {
    const float pi=3.14159265f;
    if(x>=pi) return x-2*pi;
    if(x< -pi) return x+2*pi;
    return x;
}
static double determinant(const double a[3][3]) {
    return a[0][0]*(a[1][1]*a[2][2]-a[1][2]*a[2][1])
         - a[0][1]*(a[1][0]*a[2][2]-a[1][2]*a[2][0])
         + a[0][2]*(a[1][0]*a[2][1]-a[1][1]*a[2][0]);
}
static void checkRamp(const CRampedParam& p,float start,float speed,float target,float rate,float t) {
    double h=t*t*0.5, c=(t*h)/3.0, q=(h*h)/6.0;
    double matrix[3][3]={{q,c,h},{c,h,t},{h,t,1}};
    double right[3]={double(target)-start-double(speed)*t,rate-speed,0};
    double det=determinant(matrix);
    if(fabs(det)<g_fMatrixInverseEpsilon) det=det<0?-g_fMatrixInverseEpsilon:g_fMatrixInverseEpsilon;
    for (int j=0;j<3;++j) {
        double replaced[3][3];
        memcpy(replaced,matrix,sizeof(matrix));
        for (int i=0;i<3;++i) replaced[i][j]=right[i];
        CHECK(close(p.m_coef[4-j],determinant(replaced)/det));
    }
}
int main() {
    const float durations[]={-3.0f,0.0f,0.000999f,0.001f,0.015625f,0.25f,1,2,8,64};
    const float angles[]={-7.5f,-3.14159265f,-1.25f,0,1.25f,3.14159265f,7.5f};
    for(int i=0;i<10;++i) for(int j=0;j<7;++j) for(int k=0;k<7;++k)
    for(int mode=0;mode<2;++mode) for(int speedIndex=0;speedIndex<3;++speedIndex) {
        float t=durations[i], start=angles[j], target=angles[k];
        float rate=speedIndex-1.25f, speed=(speedIndex-1)*0.75f;
        CRampedParam p;
        memset(&p,0x44,sizeof(p));
        p.m_bAngle=mode!=0; p.m_value=start; p.m_rate=speed;
        p.m_10=19.25f;
        float wanted=mode?wrap(target):target;
        float origin=start;
        if(mode) {
            float distance=wanted-start;
            if(distance>=3.14159265f) origin+=6.28318531f;
            else if(distance< -3.14159265f) origin-=6.28318531f;
        }
        p.SetTarget(target,rate,t);
        CHECK(p.m_bAngle==(mode!=0));
        CHECK(close(p.m_target,wanted));
        if(t<0.001f) {
            CHECK(close(p.m_value,wanted)&&close(p.m_coef[0],wanted));
            CHECK(p.m_time==0 && p.m_duration==0 && p.m_rate==0 && p.m_targetRate==0 && p.m_10==0);
            CHECK(p.m_coef[1]==0 && p.m_coef[2]==0 && p.m_coef[3]==0 && p.m_coef[4]==0);
        } else {
            CHECK(close(p.m_value,origin)&&close(p.m_coef[0],origin));
            CHECK(p.m_rate==speed && p.m_coef[1]==speed && p.m_targetRate==rate && p.m_duration==t && p.m_time==0 && p.m_10==19.25f);
            checkRamp(p,origin,speed,wanted,rate,t);
            float u=t*0.25f;
            double h=u*u*0.5, c=u*h/3, q=h*h/6;
            double val=origin+speed*u+p.m_coef[2]*h+p.m_coef[3]*c+p.m_coef[4]*q;
            double vel=speed+p.m_coef[2]*u+p.m_coef[3]*h+p.m_coef[4]*c;
            p.Update(u);
            CHECK(close(p.m_value,val) && close(p.m_rate,vel));
            p.Update(t);
            CHECK(close(p.m_value,wanted)&&p.m_rate==rate&&p.m_time==t);
        }
        CInterpolatedFloat made(target,t);
        CHECK(!made.m_bAngle && made.m_target==target && made.m_targetRate==0);
        CHECK(made.m_time==0 && (t<0.001f?made.m_value==target:made.m_value==0));
        ++caseNo;
    }
    printf("%lu ramp paths, %lu checks, %lu failures\n",caseNo,checks,errors);
    return errors!=0;
}
