#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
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
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData Data;
typedef std::vector<Data> Base;
static unsigned reads, writes, constructed, destroyed;
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) { ++constructed; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem()const { ++reads; return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* ptr) { ++writes; PData=reinterpret_cast<CBaseObjectPointer*>(ptr); }
#ifndef FABLE_ICICLE_EXTERNAL_CONSTRUCTORS
Data::CIcicleData() : EffectTimer(0), TrapTimer(-1) {}
Data::CIcicleData(const CIcicleData& x):PEffect(x.PEffect),PTrap(x.PTrap),EffectTimer(x.EffectTimer),TrapTimer(x.TrapTimer),Position(x.Position) {}
#endif
template<> void std::vector<Data>::_M_clear();
template<> void std::vector<Data>::_M_insert_overflow(Data*,const Data&,const std::__false_type&,unsigned int,bool);
class Records : public Base {
public:
    void Insert(unsigned i,const Data& entry,unsigned n) {
        _M_insert_overflow(begin()+i,entry,std::__false_type(),n,i==size());
    }
    void Release() { _M_clear(); _M_start=0; _M_finish=0; _M_end_of_storage._M_data=0; }
};
static unsigned long tokens[2];
static CBaseObject* token(int n){return n<0?0:reinterpret_cast<CBaseObject*>(tokens+(n%2));}
static void fill(Data& entry,int id) {
    entry.EffectTimer=id;entry.TrapTimer=-id;
    entry.Position=C3DVector(float(id),float(id+1),float(id-1));
    entry.PEffect.SetPItem(token(id%3-1)); entry.PTrap.SetPItem(token(id%2));
}
static void check(const Data& e,int id) {
    assert(e.EffectTimer==id && e.TrapTimer==-id);
    assert(e.Position.X==id && e.Position.Y==id+1 && e.Position.Z==id-1);
    assert(e.PEffect.GetPItem()==token(id%3-1) && e.PTrap.GetPItem()==token(id%2));
}
int main() {
    unsigned scenarios=0;
    for(unsigned old=0;old<=8;++old) for(unsigned pos=0;pos<=old;++pos)
    for(unsigned copies=1;copies<=4;++copies) for(unsigned phase=0;phase<4;++phase) {
        unsigned start=constructed-destroyed;
        {
            Records rows; int keys[16]; Data entry;
            for(unsigned i=0;i<old;++i) {keys[i]=int(i+phase);fill(entry,keys[i]); rows.push_back(entry);}
            int added=20+phase; fill(entry,added); rows.Insert(pos,entry,copies);
            unsigned size=old+copies; assert(rows.size()==size);
            for(unsigned i=old;i>pos;--i) keys[i-1+copies]=keys[i-1];
            for(unsigned i=0;i<copies;++i) keys[pos+i]=added;
            for(unsigned i=0;i<size;++i) check(rows[i],keys[i]);
            unsigned rm=(pos+phase)%size;
            unsigned before=writes;
            Base::iterator next=rows.erase(rows.begin()+rm); assert(next==rows.begin()+rm && rows.size()==size-1);
            assert(writes-before==2*(size-rm-1));
            for(unsigned i=0;i<size-1;++i) check(rows[i],keys[i+(i>=rm)]);
            rows.Release(); assert(rows.empty());
        }
        assert(constructed-destroyed==start); ++scenarios;
    }
    assert(scenarios==720);
    std::puts("008e4360_TEST PASS"); std::puts("008e3890_TEST PASS"); std::puts("008e3aa0_TEST PASS"); std::puts("008e34c0_TEST PASS"); std::puts("008e38d0_TEST PASS");
    return 0;
}
