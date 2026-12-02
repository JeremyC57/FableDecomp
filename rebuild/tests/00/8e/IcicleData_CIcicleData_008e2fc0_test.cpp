#define TEST_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_ICICLE_COPY_CTOR_DECL_PASS30
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CTCTrapBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultLoop.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultOutOf.h"
#include "engine/CreatureModes_IciclePoints.h"
#include "engine/NExplosiveTrailHelpers.h"
#include "engine/GFRandom.h"
#include "engine/GFLimit.h"
#include "stlport/fable_algorithm.h"
#include "stlport/position_algorithms.h"


#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData Data;
static int constructed, destroyed, reads, writes;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++constructed; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++reads; return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { ++writes; PData=reinterpret_cast<CBaseObjectPointer*>(p); }
#ifdef TEST_COPY
// The default constructor supplies storage for the input of the separate copy-constructor test.
NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData::CIcicleData() : EffectTimer(0), TrapTimer(-1) {}
#endif
int main() {
    unsigned long anchor[2]={0,0};
    for(unsigned k=0;k<256;++k) {
        unsigned long raw[11]; memset(raw,int(k),sizeof(raw));
        const int begin=constructed, end=destroyed;
#ifdef TEST_COPY
        Data from;
        CBaseObject* effect = (k&1) ? reinterpret_cast<CBaseObject*>(anchor) : 0;
        CBaseObject* trap = (k&2) ? reinterpret_cast<CBaseObject*>(anchor+1) : 0;
        from.PEffect.SetPItem(effect); from.PTrap.SetPItem(trap);
        from.EffectTimer=long(k)-128; from.TrapTimer=1000-long(k);
        from.Position=C3DVector(float(k),-float(k),0.5f*float(k));
        int r=reads, wr=writes;
        Data* item=new(raw+1) Data(from);
        assert(reads==r+2 && writes==wr+2 && constructed==begin+4);
        assert(item->PEffect.GetPItem()==effect && item->PTrap.GetPItem()==trap);
        assert(item->EffectTimer==from.EffectTimer && item->TrapTimer==from.TrapTimer);
        assert(item->Position.X==from.Position.X && item->Position.Y==from.Position.Y && item->Position.Z==from.Position.Z);
        from.PEffect.SetPItem(0); from.PTrap.SetPItem(0);
        assert(item->PEffect.GetPItem()==effect && item->PTrap.GetPItem()==trap);
#else
        Data* item=new(raw+1) Data;
        assert(constructed==begin+2 && item->PEffect.GetPItem()==0 && item->PTrap.GetPItem()==0);
        assert(item->EffectTimer==0 && item->TrapTimer==-1);
        const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&item->Position);
        for(unsigned i=0;i<sizeof(C3DVector);++i) assert(bytes[i]==k);
#endif
        assert(raw[0]==k*0x01010101u && raw[10]==raw[0]);
        item->~Data(); assert(destroyed==end+2);
    }
#ifdef TEST_COPY
    std::puts("008e2fc0_TEST PASS");
#else
    std::puts("008e2e00_TEST PASS");
#endif
    return 0;
}
