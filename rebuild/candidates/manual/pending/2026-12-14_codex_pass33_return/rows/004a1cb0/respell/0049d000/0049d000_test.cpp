#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <new>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0049d000.cpp"
#else
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitiveWeatherMask.h"

#endif
int main()
{
    int errors=0, checks=0;
    for (unsigned pass=0;pass<256;++pass) {
        C3DBoundingSphere sphere;
        C3DBoundingBox box;
        CMatrix3x4 matrix;
        unsigned char bytes[108+8], expected[sizeof(bytes)];
        memset(bytes,0xa5,sizeof(bytes));
        memset(expected,0xa5,sizeof(expected));
        unsigned long type=31, interp=pass%3, flags=0x9472e4u*pass;
        float scale=(float(pass)-80.0f)*0.25f;
        for (unsigned j=0;j<sizeof(sphere);++j) reinterpret_cast<unsigned char*>(&sphere)[j]=static_cast<unsigned char>(pass+j*3);
        for (unsigned j=0;j<sizeof(box);++j) reinterpret_cast<unsigned char*>(&box)[j]=static_cast<unsigned char>(pass+j*7);
        for (unsigned j=0;j<sizeof(matrix);++j) reinterpret_cast<unsigned char*>(&matrix)[j]=static_cast<unsigned char>(pass+j*11);
        unsigned char* object=expected+4;
        memcpy(object,&type,4); memcpy(object+4,&interp,4); memset(object+8,0,3);
        memcpy(object+0xc,&sphere,16); memcpy(object+0x1c,&box,24); memcpy(object+0x34,&matrix,48);
        memcpy(object+0x64,&scale,4); memcpy(object+0x68,&flags,4);
        CEnginePrimitiveWeatherMask* built=new(bytes+4) CEnginePrimitiveWeatherMask(sphere,box,matrix,scale,flags,static_cast<EEngineInterpolationSet>(interp));
        ++checks; errors+=static_cast<void*>(built)!=bytes+4;
        ++checks; errors+=memcmp(bytes,expected,sizeof(bytes))!=0;
    }
    printf("0049d000_TEST %s: 256 cases, %d checks, %d errors\n",errors ? "FAIL" : "PASS",checks,errors);
    return errors!=0;
}
