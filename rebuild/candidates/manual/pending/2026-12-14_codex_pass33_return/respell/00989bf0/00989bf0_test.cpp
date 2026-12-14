#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#ifndef FABLE_TEST_WITH_C4DVECTOR
#include "engine/C4DVector.h"
#include <new>
// Retain the header's selectable default constructor in a stand-alone test.
static void checkDefault()
{
    float storage[4]={ 1,2,3,4 };
    C4DVector* v=new (storage) C4DVector;
    if (static_cast<void*>(v)!=storage) abort();
}
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(bool b) { if (!b) abort(); }
static unsigned calls, destroyed;
class CDisplayManager {
public:
    unsigned long version;
    unsigned long GetPixelShaderVersion() const { ++calls; return version; }
};
struct Render { unsigned char pad[0x3a3c]; CDisplayManager* display; };
struct Device { void* slots[119]; };
static Device device;
static void** dispatch=device.slots;
struct Layout { unsigned char pad[0x60]; long offset; unsigned long count; };
struct Vector { float v[4]; };
class CPixelShaderData {
public:
    virtual ~CPixelShaderData() { ++destroyed; }
    void* shader;
    unsigned long references, count;
    long* indices;
};
class CShaderRenderManager {
public:
    void* vptr;
    Layout* layout;
    unsigned char a[0x194-8];
    Vector* lights;
    unsigned char b[0x1d0-0x198];
    Render* render;
    void* device;
    unsigned char c[12];
    CPixelShaderData* current;
    unsigned char d[0x391-0x1e8];
    bool enabled;
    unsigned char e[0x3cc-0x392];
    Vector* table;
    unsigned char f[8];
    unsigned long flags;
    void EnablePixelShaders();
    void DisablePixelShaders();
private:
    friend struct Test;
    void UpdatePixelShader();
    void UpdatePixelShaderConstants();
    void UpdateLightGlobals();
};
static CShaderRenderManager manager;
static long indices[8];
static Vector table[31];
static unsigned length;
static long __stdcall setConstants(void* d,unsigned reg,const float* v,unsigned count)
{
    check(d==&dispatch && reg==0 && count==length && count>0 && count<=8);
    for(unsigned i=0;i<count;++i) check(!memcmp(v+4*i,table+indices[i],16));
    ++calls;
    return 0;
}
struct Test {
    static void run()
    {
        manager.device=&dispatch;
        device.slots[109]=(void*)setConstants;
        manager.table=table;
        CPixelShaderData data;
        data.indices=indices;
        for(unsigned i=0;i<8192;++i) {
            manager.flags=2654435761u*i;
            unsigned long flags=manager.flags;
            calls=destroyed=0;
            for(int k=0;k<31;++k)
                for(int j=0;j<4;++j) table[k].v[j]=(float)(i*(k+1)-23*j);
            data.count=length=(i/2)%9;
            for(unsigned k=0;k<length;++k) indices[k]=(i*13+k*k)%31;
            manager.current=(i&1)?&data:0;
            manager.UpdatePixelShaderConstants();
            check(calls==((i&1)&&length?1u:0u) && manager.flags==(flags&~2u));
        }
    }
};
int main()
{
#ifndef FABLE_TEST_WITH_C4DVECTOR
    checkDefault();
#endif
    Test::run();
    puts("00989bf0_TEST PASS 8192 state transitions");
    return 0;
}
