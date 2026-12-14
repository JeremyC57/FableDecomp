#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00aeb990.cpp"
#else
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#endif
using namespace NParticleEngine;
typedef std::list<CCountedPointer<CParticleEmitter> > EList;
static unsigned char mgrmem[sizeof(CParticleEmitterManager)], emem[sizeof(CParticleEmitter)];
static unsigned char infomem[sizeof(CEnginePrimitivePrepareInfo)], engmem[8];
static unsigned passes, checks, errors, vis, prep, start, clear, kill_count, init, particles, decals, manager_start;
static bool should_draw;
static float expected;
static void check(bool ok){++checks;if(!ok)++errors;}
static void verify_this(const CParticleEmitter* who){check(who==reinterpret_cast<CParticleEmitter*>(emem));}
static void verify_info(const CEnginePrimitivePrepareInfo& info){check(&info==reinterpret_cast<CEnginePrimitivePrepareInfo*>(infomem));}
static void verify_engine(CIEngine* engine){check(engine==reinterpret_cast<CIEngine*>(engmem));}
namespace NParticleEngine {
bool RenderingEnabled;
inline void CParticleEmitter::StartFrame(float time,const CEnginePrimitivePrepareInfo& info){verify_this(this);verify_info(info);check(time==expected);++start;}
void CParticleEmitter::PreparePrimitives(float time,const CEnginePrimitivePrepareInfo& info){verify_this(this);verify_info(info);check(time==expected);++prep;}
bool CParticleEmitter::IsVisible(float time,const CEnginePrimitivePrepareInfo& info){verify_this(this);verify_info(info);check(time==expected);++vis;return should_draw;}
inline bool CParticleEmitter::Initialise(CIEngine* engine){verify_this(this);verify_engine(engine);++init;return true;}
inline void CParticleEmitter::ClearAllPrimitives(CIEngine* engine){verify_this(this);verify_engine(engine);++clear;}
inline void CParticleEmitter::ClearAllParticles(CIEngine* engine){verify_this(this);verify_engine(engine);check(particles==decals);++particles;}
inline void CParticleEmitter::ClearAllDecals(CIEngine* engine){verify_this(this);verify_engine(engine);check(particles==decals+1);++decals;}
inline void CParticleEmitter::Kill(){verify_this(this);++kill_count;}
#if 0 != 1
void CParticleEmitterManager::StartFrame(const CEnginePrimitivePrepareInfo& info){check(this==reinterpret_cast<CParticleEmitterManager*>(mgrmem));verify_info(info);++manager_start;}
#endif
}
static void prepare(EList& active,bool exists){
    memset(mgrmem,0,sizeof(mgrmem));
    memcpy(mgrmem,&active,sizeof(active));
    if(exists){
        CCountedPointer<CParticleEmitter> value;
        value.Data=reinterpret_cast<CParticleEmitter*>(emem);
        active.push_back(value);
    }
}
// Check that the linked fixture interfaces have members of the expected C++ types.
template<class Method> static bool HasFixtureMember(Method value) { return value != 0; }
int main(){
#ifdef FABLE_TEST_LINK_SUBJECT
    if (!(HasFixtureMember(&CParticleEmitter::StartFrame) && HasFixtureMember(&CParticleEmitter::Initialise) && HasFixtureMember(&CParticleEmitter::ClearAllPrimitives) && HasFixtureMember(&CParticleEmitter::ClearAllParticles) && HasFixtureMember(&CParticleEmitter::ClearAllDecals) && HasFixtureMember(&CParticleEmitter::Kill))) return 1;
#endif

    CEnginePrimitivePrepareInfo& info=*reinterpret_cast<CEnginePrimitivePrepareInfo*>(infomem);
    CParticleEmitterManager& manager=*reinterpret_cast<CParticleEmitterManager*>(mgrmem);
    CParticleEmitterList& list=*reinterpret_cast<CParticleEmitterList*>(mgrmem);
    memset(infomem,0,sizeof(infomem));info.Engine=reinterpret_cast<CIEngine*>(engmem);
    {EList sanityActive,sanityVisible;prepare(sanityActive,false);list.FindVisible(sanityVisible,0,info);check(sanityVisible.size()==0);}
    for(unsigned m=0;m<2048;++m){
        const bool exists=(m&1)!=0,dead=(m&2)!=0,ready=(m&4)!=0,always=(m&8)!=0,cont=(m&16)!=0,die=(m&32)!=0;
        should_draw=(m&64)!=0;const long limit=(m&128)?1:0;const bool cleared=(m&256)!=0;RenderingEnabled=(m&512)!=0;
        EList active,visible;prepare(active,exists);memset(emem,0,sizeof(emem));
        *reinterpret_cast<unsigned short*>(emem+0x40)=(dead?32:0)|(cont?128:0)|(ready?256:0);
        emem[0x44]=(always?16:0)|(die?32:0);
        *reinterpret_cast<long*>(mgrmem+0x1008)=limit;*reinterpret_cast<long*>(mgrmem+0x100c)=77;mgrmem[0x1010]=cleared?3:2;
        info.Interpolate.Current.WFInterpolate=(m&1024)?-3.5f:12.25f;info.Interpolate.BulletTimeCurrent.WFInterpolate=(m&1024)?0.25f:-9.0f;
        expected=always?info.Interpolate.Current.WFInterpolate:info.Interpolate.BulletTimeCurrent.WFInterpolate;
        vis=prep=start=clear=kill_count=init=particles=decals=manager_start=0;
        const bool eligible=exists&&!dead&&ready,remove_hidden=eligible&&!should_draw&&!cont&&die,shown=eligible&&should_draw&&limit;
        const bool hidden=eligible&&((!should_draw&&!remove_hidden)||(should_draw&&!limit));
#if 0 == 0
        manager.PreparePrimitives(info);
        if(RenderingEnabled){
            check(manager_start==1 && clear==0 && prep==unsigned(shown) && vis==unsigned(eligible));
            check(*reinterpret_cast<long*>(mgrmem+0x100c)==long(shown) && mgrmem[0x1010]==2);
            check(init==unsigned(exists&&!dead&&!ready)&&kill_count==unsigned(remove_hidden));
            check(particles==unsigned(hidden)&&decals==unsigned(hidden));check(active.size()==unsigned(exists&&!dead&&!remove_hidden));
        }else{
            check(manager_start==0&&clear==unsigned(exists&&!cleared)&&prep==0&&vis==0);check(*reinterpret_cast<long*>(mgrmem+0x100c)==77&&mgrmem[0x1010]==3);
            manager.PreparePrimitives(info);check(clear==unsigned(exists&&!cleared));check(active.size()==unsigned(exists));
        }
#elif 0 == 1
        manager.StartFrame(info);
        check(start==unsigned(eligible)&&vis==0&&init==0&&kill_count==0);check(active.size()==unsigned(exists&&!dead));
#else
        list.FindVisible(visible,limit,info);
        check(vis==unsigned(eligible)&&prep==0&&visible.size()==unsigned(shown));check(active.size()==unsigned(exists&&!dead&&!remove_hidden));
        if(shown)check(visible.begin()->Data==reinterpret_cast<CParticleEmitter*>(emem));
        check(init==unsigned(exists&&!dead&&!ready)&&kill_count==unsigned(remove_hidden));check(particles==unsigned(hidden)&&decals==unsigned(hidden));
#endif
        ++passes;
    }
    printf("00aeb990_TEST %s: %u cases, %u checks, %u errors\n",errors?"FAIL":"PASS",passes,checks,errors);
    return errors!=0;
}
