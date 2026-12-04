#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
// Leaf: ?Create@CTCDExplosiveTrail@@SIPAVCThing@@JABVC3DVector@@0PBV2@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_SERIALISETHINGINFO
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_CREATE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCDExplosiveTrail.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"


#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long managerWords[64],thingWords[128],driverWords[40],targetWords[128];
static CThing* object = reinterpret_cast<CThing*>(thingWords);
CThingManager* CThing::PCurrentThingManager = reinterpret_cast<CThingManager*>(managerWords);
static CThing* target = reinterpret_cast<CThing*>(targetWords);
static long currentCase, currentMap;
static int mapCalls, creates, activations, kills, normalises, physicsCalls, pointerWrites;
static const CThing* expectedTarget;
static C3DVector expectedPos, expectedFacing;

CTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector& position,const CRightHandedSet& rhs) : Position(position),Rhs(rhs) {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    PData=reinterpret_cast<CBaseObjectPointer*>(p);
    if (reinterpret_cast<unsigned long>(this) >= reinterpret_cast<unsigned long>(driverWords) &&
        reinterpret_cast<unsigned long>(this) < reinterpret_cast<unsigned long>(driverWords+40)) {
#ifdef _MSC_VER
        assert(reinterpret_cast<unsigned char*>(this)==reinterpret_cast<unsigned char*>(driverWords)+12);
#endif
        ++pointerWrites;
        assert(p==reinterpret_cast<const CBaseObject*>(expectedTarget));
    }
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return reinterpret_cast<CBaseObject*>(PData);
}
CThing* FABLE_FASTCALL CThing::Create(long defIndex,long kind,long mapNumber,bool active) {
    ++creates; assert(mapCalls==1 && defIndex==57 && kind==4 && mapNumber==currentMap && active);
    return currentCase==0 ? 0 : object;
}
bool CThing::DoActivationSequence() {
    ++activations; assert(this==object && physicsCalls==1 && pointerWrites==1);return currentCase>=3;
}
void CThing::Kill(bool value) { ++kills;assert(this==object && !value && currentCase==1); }
C3DVector& C3DVector::AccurateNormalise() {
    ++normalises;assert(Z==0);
    float square=X*X+Y*Y;
    if(square>0){float factor=float(1.0/sqrt(double(square)));X*=factor;Y*=factor;}
    return *this;
}
static bool closeEnough(float x,float y){return fabs(x-y)<0.00001;}
struct MapFixture {
    virtual ~MapFixture() {}
    virtual void slot1() {assert(false);}
    virtual void slot2() {assert(false);}
    virtual void slot3() {assert(false);}
    virtual void slot4() {assert(false);}
    virtual void slot5() {assert(false);}
    virtual void slot6() {assert(false);}
    virtual void slot7() {assert(false);}
    virtual void slot8() {assert(false);}
    virtual void slot9() {assert(false);}
    virtual void slot10() {assert(false);}
    virtual void slot11() {assert(false);}
    virtual void slot12() {assert(false);}
    virtual void slot13() {assert(false);}
    virtual void slot14() {assert(false);}
    virtual void slot15() {assert(false);}

    virtual long GetMapNumberAt(const C2DCoordI&) const { assert(false);return -1; }
    virtual long GetMapNumberAt(const C3DVector& pos) const {
        ++mapCalls;assert(pos.X==expectedPos.X && pos.Y==expectedPos.Y && pos.Z==expectedPos.Z);return currentMap;
    }
};
struct PhysicsFixture {
    virtual ~PhysicsFixture() {}
    virtual void slot1(){assert(false);}
    virtual void slot2(){assert(false);}
    virtual void ConstructFromParams(const CTCParamsBase& params) {
        const CTCParamsPhysicsBase& pp=static_cast<const CTCParamsPhysicsBase&>(params);
        ++physicsCalls;assert(normalises==1 && pointerWrites==1);
        const C3DVector& up=pp.Rhs.GetUp();const C3DVector& forward=pp.Rhs.GetForward();
        assert(up.X==0 && up.Y==0 && up.Z==1);
        assert(closeEnough(forward.X,expectedFacing.X) && closeEnough(forward.Y,expectedFacing.Y) && forward.Z==0);
        assert(pp.Position.X==expectedPos.X && pp.Position.Y==expectedPos.Y && pp.Position.Z==expectedPos.Z);
    }
};
int main() {
    MapFixture map;PhysicsFixture physics;
    managerWords[0x28/4]=reinterpret_cast<unsigned long>(&map);
    thingWords[0x5c/4]=reinterpret_cast<unsigned long>(driverWords);
    thingWords[0x60/4]=reinterpret_cast<unsigned long>(&physics);
    for(currentCase=0;currentCase<5;++currentCase) {
        mapCalls=creates=activations=kills=normalises=physicsCalls=pointerWrites=0;
        currentMap=12+currentCase;
        thingWords[0x40/4]=currentCase==1?0:0x8000;
        expectedPos=C3DVector(2.0f,-5.0f,float(currentCase));
        expectedFacing=currentCase==4?C3DVector(0,0,0):C3DVector(0.6f,-0.8f,0);
        C3DVector facing=currentCase==4?C3DVector(0,0,8):C3DVector(3,-4,16);
        expectedTarget=currentCase==4?0:target;
        CThing* actual=CTCDExplosiveTrail::Create(57,expectedPos,facing,expectedTarget);
        assert(creates==1 && mapCalls==1 && actual==(currentCase>=3?object:0));
        assert(kills==(currentCase==1) && activations==(currentCase>=2));
        assert(physicsCalls==(currentCase>=2) && normalises==(currentCase>=2));
        assert(facing.Z==(currentCase==4?8:16));
    }
    puts("008100d0_TEST PASS");
    return 0;
}