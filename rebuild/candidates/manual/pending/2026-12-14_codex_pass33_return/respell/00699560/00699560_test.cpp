#define TEST_QUAKE_ALONE
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_EARTHQUAKE_PASS33
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_FOV
#define FABLE_RETAIL_CCAMERA_UP_DIRECTION
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CGameCameraManager.h"
#include "engine/CWorld.h"

#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"


typedef CGameCameraManager::CQuake Record;
struct ArrayImage { Record *begin,*end,*capacity; };
static CGameCameraManager* manager;
static CWorld* world;
static int calls, found, reads;
static unsigned long seed;
static long frame;
static float strength, duration;
struct CameraProbe {
    virtual void Unused0() { abort(); }
    virtual void Unused1() { abort(); }
    virtual void Unused2() { abort(); }
    virtual void Unused3() { abort(); }
    virtual void Unused4() { abort(); }
    virtual void Unused5() { abort(); }
    virtual void Unused6() { abort(); }
    virtual void Unused7() { abort(); }
    virtual void Unused8() { abort(); }
    virtual bool GetManager(CGameCameraManager** out) { *out=manager; return found!=0; }
};
#ifdef TEST_SHAKE_ALONE
void CGameCameraManager::SetEarthquakeAt(const C3DVector& p,float s,float d,bool g) {
    assert(this==manager && &p==&manager->GetCamera().PeekWorldPos());
    assert(s==strength && d==duration && !g && !calls++);
}
#else
unsigned long* CWorld::GetWorldSeed() const {
    assert(this==world);
    ++reads;
    return &seed;
}
long CWorld::GetFrame() { return frame; }
float FABLE_FASTCALL GFFloatRandom(float range,unsigned long* p) {
    assert(p==&seed && range==1.0f && reads==1);
    return 0.75f;
}
long FABLE_FASTCALL GFROR13(unsigned long s) {
    assert(seed==s && reads==2);
    return long((s>>13)|(s<<19));
}
void C3DVector::Rotate(const C3DVector& axis,float angle) {
    assert(X==4 && Y==5 && Z==6 && axis.X==7 && axis.Y==8 && axis.Z==9);
    assert(angle==0.75f && !calls++);
    X=12;
}
#endif
int main() {
    unsigned long m[(sizeof(CGameCameraManager)+3)/4]={0};
    unsigned long w[(sizeof(CWorld)+3)/4]={0};
    unsigned long s[(sizeof(CGameScriptInterface)+3)/4]={0};
    manager=reinterpret_cast<CGameCameraManager*>(m);
    world=reinterpret_cast<CWorld*>(w);
    CameraProbe camera;
    *reinterpret_cast<CWorld**>(s+1)=world;
    *reinterpret_cast<CameraProbe**>(w+13)=&camera;
    *reinterpret_cast<CWorld**>(m+29)=world;
    for (int j=1;j<=9;++j) reinterpret_cast<float*>(m)[j]=float(j);
    ArrayImage& a=*reinterpret_cast<ArrayImage*>(m+59);
    for (unsigned i=0;i<8192;++i) {
        seed=i*1740631u;
        unsigned long next=seed*9377u+9439u;
        next=(next>>13)|(next<<19);
        strength=float(i%64)*0.25f;
        duration=float(i%13)*0.5f;
        frame=i*3;
        calls=reads=0;
        found=(i&1)!=0;
        bool global=(i&8)!=0;
        unsigned count=(i>>4)%8, size=count+((i>>2)&1);
        a.begin=size?static_cast<Record*>(malloc(size*sizeof(Record))):0;
        a.end=count?a.begin+count:a.begin;
        a.capacity=size?a.begin+size:a.begin;
        if (size) memset(a.begin,0x35,sizeof(Record)*size);
#ifdef TEST_QUAKE_ALONE
        found=1;
        manager->SetEarthquakeAt(manager->GetCamera().PeekWorldPos(),strength,duration,global);
#else
        global=false;
        reinterpret_cast<CGameScriptInterface*>(s)->CGameScriptInterface::CameraShake(strength,duration);
#endif
        assert(calls==found);
#ifndef TEST_SHAKE_ALONE
        if (found) {
            assert(reads==2 && seed==next && a.end==a.begin+count+1);
            const Record& r=a.begin[count];
            assert(r.Position.X==1 && r.Position.Y==2 && r.Position.Z==3);
            assert(r.Axis.X==12 && r.Axis.Y==5 && r.Axis.Z==6 && r.Frame==frame);
            assert(r.Amplitude==strength && r.Duration==duration && r.Frequency==2);
            assert(r.Phase==((next&1)?-1.0f:1.0f) && r.Global==global);
            assert(a.capacity-a.begin==int(count==size ? (count? count*2:1) : size));
        } else assert(!reads);
        for (unsigned k=0;k<count;++k) assert(a.begin[k].Frame==0x35353535);
#endif
        free(a.begin);
    }
    puts("PASS 8192 camera and earthquake scenarios");
}
