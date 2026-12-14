#ifdef _MSC_VER
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#endif
#ifndef _MSC_VER
#include <vector>
#define FABLE_STLPORT_CONTAINERS_H
#define __fastcall
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETCENTERDIAG
#include <stdio.h>
#include <stdlib.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CMATRIX4X4_OBB_INPLACE_PASS32
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_OBB
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#define FABLE_RETAIL_CMATRIX4X4_INITIALISETRANSPOSED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"
#include "engine/CMatrix4x4.h"
#else
#include "../../../src/compiled/00/ad/C3DBoundingBox_InitialiseFromOBB_00ade080.cpp"
#endif
// Use the real matrix transform for standalone runs. A full-owner build
// supplies the same member from the matrix translation unit.
#ifndef FABLE_TEST_WITH_MATRIX_OWNER
#define FABLE_RETAIL_MATRIX_ALIGNED_TRANSPOSE_MEMBER_PASS33
#include "engine/CMatrix4x4AlignedTransformTransposedAssumeW.h"
namespace {
template<class T> struct MatrixTransform {
    typedef void (T::*Transform)(const C4DVector*, C4DVector*, unsigned long, float) const;
    static Transform Member() { return &T::AlignedTransformTransposedAssumeW; }
};
template struct MatrixTransform<CMatrix4x4>;
}
#endif
bool GEnableSIMD=false;
#ifdef FABLE_TEST_WITH_MATRIX_OWNER
// The landed matrix translation unit still uses this legacy alias.
bool g_SSEAvailable=false;
#endif
static bool same(const C3DVector& a,const C3DVector& b) {return a.X==b.X && a.Y==b.Y && a.Z==b.Z;}
int main(){
    for(int mode=0;mode<2;++mode)for(int kind=0;kind<6;++kind)for(int box=0;box<4;++box){
        GEnableSIMD=mode!=0;
#ifdef FABLE_TEST_WITH_MATRIX_OWNER
        g_SSEAvailable=GEnableSIMD;
#endif
        C3DBoundingBox src,out;
        C3DVector center(3.0f,-2.0f,7.0f), half(box?2.0f:0.0f,box>=2?1.0f:0.0f,box>=3?4.0f:0.0f);
        src.SetCenterDiag(center,half);
        CMatrix3x4 m;
        m.E11=kind==1?0.0f:kind==2?-2.0f:1.0f; m.E21=kind==1?-1.0f:kind==3?2.0f:0.0f;m.E31=kind==4?0.5f:0.0f;m.E41=kind?10.0f:0.0f;
        m.E12=kind==1?1.0f:0.0f; m.E22=kind==1?0.0f:kind==5?0.5f:1.0f;m.E32=kind==4?-1.0f:0.0f;m.E42=kind?-4.0f:0.0f;
        m.E13=kind==4?-1.0f:0.0f; m.E23=kind==4?2.0f:0.0f;m.E33=kind==3?0.0f:1.0f;m.E43=kind?8.0f:0.0f;
        C3DVector low,high;
        for(int index=0;index<8;++index){
            const float x=center.X+((index&1)?half.X:-half.X);
            const float y=center.Y+((index&2)?half.Y:-half.Y);
            const float z=center.Z+((index&4)?half.Z:-half.Z);
            C3DVector p(x*m.E11+y*m.E21+z*m.E31+m.E41,x*m.E12+y*m.E22+z*m.E32+m.E42,x*m.E13+y*m.E23+z*m.E33+m.E43);
            if(!index){low=p;high=p;}else{
                if(p.X<low.X)low.X=p.X;if(p.Y<low.Y)low.Y=p.Y;if(p.Z<low.Z)low.Z=p.Z;
                if(p.X>high.X)high.X=p.X;if(p.Y>high.Y)high.Y=p.Y;if(p.Z>high.Z)high.Z=p.Z;
            }
        }
        out.InitialiseFromOBB(src,m);if(!same(out.PeekMinCoord(),low)||!same(out.PeekMaxCoord(),high))abort();
        src.InitialiseFromOBB(src,m);if(!same(src.PeekMinCoord(),low)||!same(src.PeekMaxCoord(),high))abort();
    }
    puts("00ade080_TEST PASS");return 0;
}
