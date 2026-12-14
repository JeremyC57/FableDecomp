#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_OWNER_PASS32
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_COMPONENT_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_CPARTICLE_BOUNDING_POS_PASS32
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_PASS24
#define FABLE_RETAIL_CPARTICLE_BOUNDING_RECORDED_PASS24
#define FABLE_RETAIL_CPARTICLESYSTEM_BOUNDING_TRANSFORM_PASS24
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_MULASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ADDTOBOUNDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_C2DVECTOR_INLINE
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/GFPackFloat.h"
#include "engine/GFGetInterpolatedValue.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/GFFastFloatToLong.h"
#include "engine/CPSCRenderSprite.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicInfoFrame.h"
using namespace NParticleEngine;
const float DELTA_NOTIONAL_ZERO=0.0001f;
static int trial,added,cleared,frames,transforms;
#define CHECK(c) do{if(!(c)){printf("trial %d at line %d\n",trial,__LINE__);exit(2);}}while(0)
template<class T> struct Image {
    union {unsigned long alignment; unsigned char data[sizeof(T)];};
    T* reset(){memset(data,0,sizeof(data));return reinterpret_cast<T*>(data);}
    template<class U> void put(unsigned offset,U value) {CHECK(offset+sizeof(value)<=sizeof(T));memcpy(data+offset,&value,sizeof(value));}
};
static Image<CGraphicDataBank> bank;
static Image<CGraphicInfo> graphic[2];
static Image<CGraphicInfoFrame> frame;
static Image<C3DBoundingSphere> sphere;
static Image<CParticleUpdateParameters<unsigned long,unsigned long> > params;
static Image<CParticle> samples[2];
struct RenderSetup : CPSCRenderSprite {
    void select(int flags,int length) {
        SpriteBankIndex=flags&1; TrailBankIndex=flags&2;
        StartRenderSize=0;EndRenderSize=2047;
        TrailWidth=flags&4?1023:0;
        TrailLengthInteger=length; AnimationTimeSecs=0;
        ForceAnimationTime=(flags&8)!=0;
    }
};
struct SystemSetup : CParticleSystem {
    void select(int flags) {
        StayWithEmitter=(flags&16)!=0;
        ScaleParticles=(flags&32)!=0;
        Scale.X=flags&64?4.0f:1.0f;Scale.Y=3.0f;Scale.Z=flags&128?5.0f:2.0f;
    }
};
static Image<RenderSetup> render;
static Image<SystemSetup> systemImage;
static unsigned long FABLE_FASTCALL frameCount(const CGraphicDataBank*,void*,unsigned long i){
    CHECK(i==1);++frames;return 4;
}
namespace NParticleEngine {
inline long FABLE_FASTCALL GetTickRate(){return 20;}
inline const CGraphicDataBank& FABLE_FASTCALL GetGraphicBank(){return *reinterpret_cast<CGraphicDataBank*>(bank.data);}
inline void CParticleSystem::GetSystemTransform(CMatrix3x4& m) const{
    ++transforms;memset(&m,0,sizeof(m));m.E11=m.E22=m.E33=1.0f;
    m.E41=7.0f;m.E42=-3.0f;m.E43=2.0f;
}
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
inline void CParticleSystem::ClearParticle(ParticleIterator& it){
    CHECK(*it==reinterpret_cast<CParticle*>(samples[1].data));++cleared;
}
#endif
}
struct Result{float x,y,z,r;};
static Result result[4];
inline void C3DBoundingSphere::AddToBounds(const C3DVector& v,float r) {
    CHECK(added<4&&this==reinterpret_cast<C3DBoundingSphere*>(sphere.data));
    Result& e=result[added++]; e.x=v.X;e.y=v.Y;e.z=v.Z;e.r=r;
}
static void expect(int k,float x,float y,float z,float r) {
    CHECK(k<added);const Result& v=result[k];
    CHECK(fabs(v.x-x)<0.001f&&fabs(v.y-y)<0.001f&&fabs(v.z-z)<0.001f&&fabs(v.r-r)<0.002f);
}
static void run(int flags,int kind,int t) {
    ++trial;added=cleared=frames=transforms=0;
    const int length[]={0,500,1200,2000,3500};
    const float clock[]={-1.0f,0.0f,0.25f,0.5f,1.0f,1.5f,1.5f,0.5f,0.25f};
    float fraction=(t%3)*0.5f; float normal=clock[t];
    RenderSetup* renderer=render.reset(); renderer->select(flags,length[kind]);
    SystemSetup* sys=systemImage.reset();sys->select(flags);sys->SetNormalisedTime(true,normal);
    typedef std::list<CParticle*> Collection;
    Collection* particles=new(&sys->GetParticleList()) Collection;
    const int life=(t==0||t>=7)?0:3;
    if(t!=5) {
        CParticle* a=samples[0].reset();samples[0].put<short>(0x72,short(life));
        samples[0].data[0x74]=128;samples[0].data[0x7a]=1;
        samples[0].put<short>(0x76,9);
        for(int j=0;j!=4;++j) {
            samples[0].put<float>(0x29+12*j,10.0f-4*j);
            samples[0].put<float>(0x2d+12*j,1);
            samples[0].put<float>(0x31+12*j,-2);
        }
        particles->push_back(a);
        CParticle* b=samples[1].reset();samples[1].put<short>(0x72,6);samples[1].put<short>(0x76,t==1?8:5);
        particles->push_back(b);
    }
    bool valid=renderer->CPSCRenderSprite::AddToBoundingSphere(*sphere.reset(),fraction,*sys,*params.reset());
    bool draw=(flags&3)&&t!=0&&t!=5;
    CHECK(valid==draw&&frames==(flags&1));
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
    CHECK(cleared==((flags&3)&&t!=1&&t!=5));
#else
    if(t!=5) CHECK(samples[1].data[0x76]==(t==1?8:5));
#endif
    CHECK(transforms==((flags&16)&&draw?1+!!(flags&2):0));
    int n=0;
    if(draw) {
        float x=6.0f+fraction*4.0f+((flags&16)?7:0), y=(flags&16)?-2.0f:1.0f,z=(flags&16)?0:-2.0f;
        if(flags&2) {
            float gap=length[kind]>2000?8.0f:length[kind]*0.004f;
            expect(n++,x-gap*0.5f,y,z,(flags&4)?5.0f:gap*0.5f);
        }
        if(flags&1) {
            float phase=normal>=1?0.9999f:normal;
            if(flags&8)phase=(float)fmod((life-128.0/255.0+fraction)/2,1.0);
            float scale=(flags&32)?((flags&128)?5.0f:(flags&64)?4.0f:3.0f):1.0f;
            expect(n++,x,y,z,10.0f*(float)fabs(phase)*scale*(float)sqrt(1.25f));
        }
    }
    CHECK(added==n);particles->~Collection();
}
template<class T> static void require(T p){CHECK(p!=0);}
int main() {
    require(&CParticleSystem::ClearParticle);
    CHECK(NParticleEngine::GetTickRate()==20 && &NParticleEngine::GetGraphicBank()==reinterpret_cast<CGraphicDataBank*>(bank.data));
    CMatrix3x4 transform;
    reinterpret_cast<SystemSetup*>(systemImage.data)->GetSystemTransform(transform);
    CHECK(transform.E41==7 && transform.E42==-3 && transform.E43==2);
    C3DVector origin;
    origin.X=1; origin.Y=2; origin.Z=3;
    reinterpret_cast<C3DBoundingSphere*>(sphere.data)->AddToBounds(origin,4);
    expect(0,1,2,3,4);
    void* table[21]={0};table[20]=reinterpret_cast<void*>(&frameCount);
    bank.reset();bank.put<void**>(0,table);
    CGraphicInfo* first=graphic[0].reset();
    CHECK(sizeof(Image<CGraphicInfo>)==sizeof(CGraphicInfo));
    bank.put<CGraphicInfo*>(0x1e0,first);bank.put<CGraphicInfo*>(0x1e4,first+2);
    graphic[1].put<unsigned short>(6,8);graphic[1].put<unsigned short>(8,4);
    graphic[1].put<CGraphicInfoFrame*>(0x28,frame.reset());frame.put<CGraphicInfo*>(12,first+1);
    for(int flags=0;flags<256;++flags)for(int kind=0;kind<5;++kind)for(int t=0;t<9;++t)run(flags,kind,t);
    printf("%d configurations\n00afae50_TEST PASS\n",trial);return 0;
}
