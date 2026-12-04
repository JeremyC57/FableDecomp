#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
// Leaf: ?FrameUpdate@CTCBob@@UAEXXZ
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CSHIPDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSHIPDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShipDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBob.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// The mock virtual receivers have the documented i386 object layout. The
// host Itanium and retail Microsoft ABIs give virtuals different slot numbers.
#ifdef _MSC_VER
#define FIXCALL __fastcall
#define FIXTHIS void* self, void*
#else
#define FIXCALL
#define FIXTHIS void* self
template<class P> static unsigned hostSlot(P member) {
    long representation[2];
    memcpy(representation, &member, sizeof(representation));
    assert((representation[0]&1)!=0 && representation[1]==0);
    return (representation[0]-1)/sizeof(void*);
}
#endif
static unsigned long thing[128], physics[2], baseDef[16], ship[20], bob[16];
static unsigned long manager[64], world[128], timeManager[32];
static void* thingTable[128], *physicsTable[128], *baseTable[64];
static CDefClassBase::CSubDefInfo info;
static int testCase, nameCount, lookups, reads, frameReads, rotations, positions, orientations, drawable;
static const int frames[] = {0,0,15,30,45,15};
static const int days[] = {0,2,3,4,1,5};
static const bool expectedVisible[] = {false,true,true,false,true,true};
static const float phases[] = {0,0,1,0,-1,1};
static const float cosines[] = {0,1,0,-1,0,0};
extern const double TWO_PI = 6.283185482025146484375; // Original double at 0124F2B8, exactly promoted from its float value.
static bool nearValue(float a,float b) { return fabs(a-b)<0.00001; }
static bool vectorIs(const C3DVector& v,float x,float y,float z) {
    return nearValue(v.X,x) && nearValue(v.Y,y) && nearValue(v.Z,z);
}
CCharString::CCharString(const char* type, long length) {
    assert(strcmp(type,"CShipDef")==0 && length==-1 && !nameCount);
    ++nameCount;
}
CCharString::~CCharString() { assert(nameCount==1);--nameCount; }
static const CDefClassBase::CSubDefInfo* FIXCALL subdefInfo(FIXTHIS,const CCharString&) {
    assert(self==baseDef && nameCount==1 && !lookups);
    ++lookups;
    return testCase?&info:0;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this==reinterpret_cast<CDefinitionManager*>(manager) && index==203 && lookups==1 && reads==0);
    ++reads;
    ++ship[1];
    return CDefPointer<CDefClassBase>(reinterpret_cast<CDefClassBase*>(ship));
}
CWorld& CTCBase::GetWorld() const {
    assert(this==reinterpret_cast<CTCBase*>(bob) && reads==1);
    return *reinterpret_cast<CWorld*>(world);
}
long FABLE_FASTCALL CWorld::GetFrame() { ++frameReads;return frames[testCase]; }
void CRightHandedSet::Rotate(const C3DVector& axis,float angle) {
    if (rotations++==0) {
        assert(vectorIs(axis,0,1,0) && nearValue(angle,3*phases[testCase]));
        Forward=C3DVector(2,3,5);
        Up=C3DVector(7,11,13);
    } else {
        assert(rotations==2 && vectorIs(axis,-16,9,1) && nearValue(angle,2*cosines[testCase]));
        Up=C3DVector(17,19,23);
    }
}
static void FIXCALL setPosition(FIXTHIS,const C3DVector& pos) {
    assert(self==physics && rotations==2 && !positions++);
    assert(vectorIs(pos,10,-8,6+4*phases[testCase]));
}
static void FIXCALL setRHSet(FIXTHIS,const CRightHandedSet& rhs) {
    assert(self==physics && positions==1 && !orientations++);
    assert(vectorIs(rhs.GetUp(),17,19,23) && vectorIs(rhs.GetForward(),2,3,5));
}
static void FIXCALL setDrawable(FIXTHIS,bool visible) {
    assert(self==thing && orientations==1 && !drawable++);
    assert(visible==expectedVisible[testCase]);
}
int main() {
#ifdef _MSC_VER
    const unsigned subdefSlot=14, positionSlot=30, orientationSlot=75, drawableSlot=28;
#else
    typedef const CDefClassBase::CSubDefInfo* (CDefClassBase::*FindSubdef)(const CCharString&) const;
    const unsigned subdefSlot=hostSlot(static_cast<FindSubdef>(&CDefClassBase::GetPSubDefInfo));
    const unsigned positionSlot=hostSlot(&CTCPhysicsBase::SetPosition);
    const unsigned orientationSlot=hostSlot(&CTCPhysicsBase::SetRHSet);
    const unsigned drawableSlot=hostSlot(&CThing::SetAsDrawable);
#endif
    baseTable[subdefSlot]=reinterpret_cast<void*>(&subdefInfo);
    physicsTable[positionSlot]=reinterpret_cast<void*>(&setPosition);
    physicsTable[orientationSlot]=reinterpret_cast<void*>(&setRHSet);
    thingTable[drawableSlot]=reinterpret_cast<void*>(&setDrawable);
    baseDef[0]=reinterpret_cast<unsigned long>(baseTable);
    baseDef[1]=7;
    baseDef[0x1c/4]=reinterpret_cast<unsigned long>(manager);
    physics[0]=reinterpret_cast<unsigned long>(physicsTable);
    thing[0]=reinterpret_cast<unsigned long>(thingTable);
    thing[0x60/4]=reinterpret_cast<unsigned long>(physics);
    thing[0x70/4]=reinterpret_cast<unsigned long>(baseDef);
    bob[1]=reinterpret_cast<unsigned long>(thing);
    C3DVector* input=reinterpret_cast<C3DVector*>(bob+3);
    input[0]=C3DVector(0,0,1);input[1]=C3DVector(0,1,0);input[2]=C3DVector(10,-8,6);
    world[0x1c/4]=reinterpret_cast<unsigned long>(timeManager);
    CShipDef* definition=reinterpret_cast<CShipDef*>(ship);
    ship[1]=8;
    definition->SightingFrequency=5;definition->SightingOffset=2;definition->DaysVisible=1;
    definition->Swell=4;definition->Pitch=2;definition->Roll=3;definition->WaveLength=4;
    info.DefIndex=203;
    for(testCase=0;testCase<6;++testCase) {
        nameCount=lookups=reads=frameReads=rotations=positions=orientations=drawable=0;
        timeManager[0x14/4]=days[testCase];bob[0x30/4]=testCase==5;
        reinterpret_cast<CTCBob*>(bob)->CTCBob::FrameUpdate();
        assert(lookups==1 && !nameCount && baseDef[1]==7 && ship[1]==8);
        assert(reads==!!testCase && frameReads==!!testCase && rotations==2*!!testCase);
        assert(positions==!!testCase && orientations==!!testCase && drawable==!!testCase);
        assert(vectorIs(input[0],0,0,1) && vectorIs(input[1],0,1,0) && vectorIs(input[2],10,-8,6));
    }
    puts("007877e0_TEST PASS");
    return 0;
}