#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
// Leaf: ?OnDeactivate@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_ICICLE_ASSAULT_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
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


#include "engine/CThingAICreature.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault Mode;
typedef Mode::CIcicleData Data;
typedef std::vector<Data> Icicles;
struct Memory {
    unsigned long words[256];
    void* at(unsigned offset=0) { return reinterpret_cast<char*>(words)+offset; }
    void store(unsigned offset,void* p) { std::memcpy(at(offset),&p,sizeof(p)); }
};

static Memory mode, parent, traps[4], components[4];
static unsigned long pairs[4][2];
static unsigned baseCalls, resumes, resets[4], constructed, destroyed, scenario;
static void check(bool ok, int line) {
    if (!ok) { std::printf("case %u line %d\n",scenario,line); std::exit(1); }
}
#define CHECK(x) check((x),__LINE__)
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {++constructed;}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {++destroyed;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return reinterpret_cast<CBaseObject*>(PData);}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {PData=reinterpret_cast<CBaseObjectPointer*>(p);}
Data::CIcicleData() : EffectTimer(0),TrapTimer(-1) {}
void CModeStandBase::OnDeactivate() {CHECK(this==mode.at()); ++baseCalls;}
void CThingAICreature::SuspendAI(bool suspended,void* source) {
    CHECK(this==parent.at() && !suspended && !source && baseCalls==1); ++resumes;
}
void CTCTrapBase::ManualReset() {
    for (unsigned i=0;i<4;++i) if (this==components[i].at()) {
        CHECK(components[i].words[0x5c/4]==4 && baseCalls==1); ++resets[i]; return;
    }
    CHECK(false);
}
int main() {
    for (unsigned type=0;type<4;++type) for(unsigned count=0;count<=4;++count) {
        unsigned combinations=1; for(unsigned j=0;j<count;++j) combinations*=3;
        for(unsigned mask=0;mask<combinations;++mask) {
            ++scenario; std::memset(&mode,0,sizeof(mode)); mode.store(4,parent.at());
            *static_cast<unsigned char*>(parent.at(0x10))=static_cast<unsigned char>(type);
            Icicles* entries=new(mode.at(0x84)) Icicles;
            unsigned states[4], choices=mask, starting=constructed-destroyed;
            for(unsigned i=0;i<count;++i) {
                unsigned state=choices%3; choices/=3; states[i]=state;
                Data record; record.EffectTimer=i; record.TrapTimer=-2;
                if(state) record.PTrap.SetPItem(reinterpret_cast<CBaseObject*>(traps[i].at()));
                *static_cast<unsigned char*>(traps[i].at(0x91))=state==1;
                traps[i].words[0x2c/4]=0x20000000ul;
                pairs[i][0]=125; pairs[i][1]=reinterpret_cast<unsigned long>(components[i].at());
                traps[i].store(0x44,pairs[i]); traps[i].store(0x48,pairs[i]+2); traps[i].store(0x4c,pairs[i]+2);
                components[i].words[0x5c/4]=0; entries->push_back(record);
            }
            std::memset(resets,0,sizeof(resets));baseCalls=resumes=0;
            static_cast<Mode*>(mode.at())->Mode::OnDeactivate();
            CHECK(entries->empty() && baseCalls==1 && resumes==unsigned(type==1));
            for(unsigned i=0;i<count;++i) CHECK(resets[i]==unsigned(states[i]==2));
            entries->~Icicles(); CHECK(constructed-destroyed==starting);
        }
    }
    CHECK(scenario==484); std::printf("008d9650_TEST PASS %u\n",scenario);return 0;
}
