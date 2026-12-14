#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_RUMBLE_ACTIVATION_PASS33
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDRumble.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
class CRumbleDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CRumbleDef"); }
    std::map<EQuakeStrength,float> QuakeIntensities;
    std::map<EQuakeLength,float> QuakeDurations;
};
FABLE_STATIC_ASSERT(sizeof(CRumbleDef)==0x40);

static unsigned created, released;
CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
    ++created;
}
CResource::~CResource() { ++released; }
void CIVCountedPointeeBase::Delete() const { abort(); }
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&,long,long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&) const { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >*
CDefClassBase::GetPSubDefInfoMap() { abort(); }
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString)  {  }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
void CParentDefClassBase::RemoveSubDef(const CCharString&)  {  }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return 0; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap()  { return 0; }
CSubDefClassBase::CSubDefClassBase() {}
CParentDefClassBase::~CParentDefClassBase() {}
namespace std {
// Fixture trees have at most four nodes. Vary the shape using sorted insertion.
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* n, _Rb_tree_node_base*& root)
{
    assert(n && root);
    n->_M_color = true;
}
}


static CDefClassBase::CSubDefInfo info;
static unsigned step, calls, deleted;
static const C3DVector* position;
static float expectedStrength, expectedLength;
static bool expectedGlobal, returnNull;
static long parentRefs, subRefs;
static CGameDefinitionManager* active;

struct TestThing : CThingBaseDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    void Delete() const { assert(!IVRefCount); deleted |= 2; }
    const CSubDefInfo* GetPSubDefInfo(const CCharString& name) const {
        assert(step == 1 && !strcmp(name.GetAsCharArray(),"CRumbleDef"));
        ++step;
        return &info;
    }
};
struct TestRumble : CRumbleDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    void Delete() const { assert(!IVRefCount); deleted |= 1; }
};
static TestThing* thing;
static TestRumble* rumble;

#ifndef FABLE_TEST_RUMBLE_STRINGS
template<> void CBasicString<char>::SetString(const char* text, unsigned long n)
{
    PData = const_cast<char*>(text);
    StringLength = n;
    DataLength = n + 1;
}
CCharString::CCharString(const char* s, long n)
    : PStringData(new CCharStringData(s, strlen(s)))
{
    assert(s && n == -1);

}
CCharString::~CCharString() { delete PStringData; }
const char CCharString::NullChar = 0;
#endif

#ifndef FABLE_TEST_RUMBLE_MANAGER
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { return *active; }
#endif
CDefPointer<const CDefClassBase>
CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const
{
    assert(this == active && !strcmp(name.GetAsCharArray(), "THING_RUMBLE"));
    assert(step == 0);
    ++step;
    CDefPointer<const CDefClassBase> result;
    result.Object = thing;
    ++thing->IVRefCount;
    return result;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    assert(this == active && index == info.DefIndex && step == 2);
    ++step;
    CDefPointer<CDefClassBase> result;
    result.Object = rumble;
    ++rumble->IVRefCount;
    return result;
}

CThing* FABLE_FASTCALL CTCDRumble::Create(const C3DVector& pos, float strength, float length, bool global)
{
    assert(step == 3 && &pos == position && strength == expectedStrength);
    assert(length == expectedLength && global == expectedGlobal);
    assert(thing->IVRefCount == parentRefs+1 && rumble->IVRefCount == subRefs+1 && !deleted);
    ++calls;
    return returnNull ? 0 : reinterpret_cast<CThing*>(thing);
}

class CThing {
public:
    unsigned char _pad00[0x70];
    CThingBaseDef* PDef;                                // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Dead : 1;                             // +0x91 bit 0
    const C3DVector& GetPos() const;               // 0x004C73D0
    long GetJoystickDeviceNumber() const;               // 0x004C7CA0
};
class CThingPlayerCreature : public CThing { };
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                             // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#include "engine/CGameCameraManager.h"
class CameraProbe { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetGameCameraManager(CGameCameraManager** out);   // slot 9 (+0x24)
};
class CWorld { public:
    unsigned char      _pad00[0x34];
    CameraProbe* PCurrentGameCamera;              // +0x34
    bool GetGameCameraManager(CGameCameraManager** out) { return PCurrentGameCamera->GetGameCameraManager(out); }
};
struct InitProbe {
    float MaxLevel;                                     // +0x00
    float Smoothness;                                   // +0x04
    float AttackTime;                                   // +0x08
    float DecayTime;                                    // +0x0c
    bool  Cumulative;                                   // +0x10
    InitProbe(float maxLevel, float smoothness, float attackTime, float decayTime, bool cumulative)
        : MaxLevel(maxLevel), Smoothness(smoothness), AttackTime(attackTime), DecayTime(decayTime), Cumulative(cumulative) { }
};
struct JoystickProbe {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void StartRumble(long type, const InitProbe* init, bool replace);   // slot 17 (+0x44)
};
struct CJoystickEntry {
    JoystickProbe* Device;
    long             Index;
};
class CInputManager { public:
    unsigned char   _pad00[0x2c];
    CJoystickEntry* Joysticks;                          // +0x2c
};
extern CInputManager* GPInputManager;                   // 0x013B8388 ?GPInputManager@@3PAVCInputManager@@A
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
// Naming (NF481 gen): 0x007F1840 ?GetRumbleDistanceAttenuationAtPos@NRumble@@YIMABVC3DVector@@0@Z (was ?RumbleDistanceFalloff@@YIMABVC3DVector@@0@Z, FREE)
class C3DVector;  // NF481: forward declaration
namespace NRumble { float __fastcall GetRumbleDistanceAttenuationAtPos(C3DVector const &, C3DVector const &); }  /* NF481: PDB declaration (bodiless, r3) */   // 0x007F1840


struct Activation {
    void* table;
    CThing* parent;
    unsigned long flags;
    TestRumble* definition;
    float strength, length;
    bool global;
    long timer;
};
FABLE_STATIC_ASSERT(sizeof(Activation)==sizeof(CTCDRumble));
static Activation image;
static CThing parentThing;
static CThingPlayerCreature playerThing;
static C3DVector source, dest;
static CWorld world;
static CPlayer player;
static CPlayerManager* players;
static unsigned long managerSpace[512];
static CGameCameraManager& cameraManager=*reinterpret_cast<CGameCameraManager*>(managerSpace);
static CJoystickEntry devices[4];
static CInputManager input;
CInputManager* GPInputManager=&input;
long CMainGameComponent::ConstantFPS=30;
static unsigned seed, triggered, quake, rangeCalls, joystick;
CWorld& CTCBase::GetWorld() const {
    assert(step==3 && image.definition==rumble);
    return world;
}
CPlayerManager& CTCBase::GetPlayerManager() { return *players; }
CPlayer& CPlayerManager::GetMainPlayer() { assert(this==players); return player; }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const {
    assert(this==&player);
    return seed&2 ? &playerThing:0;
}
const C3DVector& CThing::GetPos() const {
    if (this==&parentThing) return source;
    assert(this==&playerThing);
    return dest;
}
long CThing::GetJoystickDeviceNumber() const {
    assert(this==&playerThing);
    return joystick;
}
float FABLE_FASTCALL NRumble::GetRumbleDistanceAttenuationAtPos(const C3DVector& a,const C3DVector& b) {
    assert(&a==&source && &b==&dest && !image.global && !rangeCalls++);
    return 0.25f;
}
bool CameraProbe::GetGameCameraManager(CGameCameraManager** out) {
    *out=&cameraManager;
    return (seed&1)!=0;
}
void CGameCameraManager::SetEarthquakeAt(const C3DVector& p,float s,float l,bool g) {
    assert(this==&cameraManager && &p==&source && !quake++);
    assert(s==image.strength && l==image.length && g==image.global);
}
void JoystickProbe::StartRumble(long type,const InitProbe* p,bool again) {
    assert(type==4 && p && !again && !triggered++);
    assert(p->MaxLevel==image.strength*(image.global?1.0f:0.25f));
    assert(p->Smoothness==0.5f && !p->Cumulative);
    const float attack=0.2f*image.length, decay=0.8f*image.length;
    assert(p->AttackTime==attack && p->DecayTime==decay);
}
void JoystickProbe::v00() { abort(); }
void JoystickProbe::v01() { abort(); }
void JoystickProbe::v02() { abort(); }
void JoystickProbe::v03() { abort(); }
void JoystickProbe::v04() { abort(); }
void JoystickProbe::v05() { abort(); }
void JoystickProbe::v06() { abort(); }
void JoystickProbe::v07() { abort(); }
void JoystickProbe::v08() { abort(); }
void JoystickProbe::v09() { abort(); }
void JoystickProbe::v10() { abort(); }
void JoystickProbe::v11() { abort(); }
void JoystickProbe::v12() { abort(); }
void JoystickProbe::v13() { abort(); }
void JoystickProbe::v14() { abort(); }
void JoystickProbe::v15() { abort(); }
void JoystickProbe::v16() { abort(); }
void CameraProbe::v00() { abort(); }
void CameraProbe::v01() { abort(); }
void CameraProbe::v02() { abort(); }
void CameraProbe::v03() { abort(); }
void CameraProbe::v04() { abort(); }
void CameraProbe::v05() { abort(); }
void CameraProbe::v06() { abort(); }
void CameraProbe::v07() { abort(); }
void CameraProbe::v08() { abort(); }

int main() {
    unsigned long data[(sizeof(CGameDefinitionManager)+3)/4]={0};
    active=reinterpret_cast<CGameDefinitionManager*>(data);
    unsigned long storage[128]={0};
    players=reinterpret_cast<CPlayerManager*>(storage);
    CameraProbe camera;
    JoystickProbe device;
    world.PCurrentGameCamera=&camera;
    input.Joysticks=devices;
    for (seed=0;seed<8192;++seed) {
        TestThing parent;
        TestRumble current,previous;
        thing=&parent;
        rumble=&current;
        parent.PDefManager=active;
        info.DefIndex=1+seed;
        parentThing.PDef=&parent;
        image.parent=&parentThing;
        image.strength=(1+(seed>>6)%31)*0.25f;
        image.length=(1+(seed>>8)%23)*0.5f;
        image.global=(seed&8)!=0;
        image.timer=-2;
        playerThing.Dead=(seed&4)!=0;
        joystick=(seed>>4)%4;
        memset(devices,0,sizeof(devices));
        devices[joystick].Device=&device;
        image.definition=(seed&64)?&previous:((seed&128)?&current:0);
        previous.IVRefCount=1+(image.definition==&previous);
        current.IVRefCount=1+(image.definition==&current);
        parent.IVRefCount=1;
        step=1;
        triggered=quake=rangeCalls=deleted=0;
        reinterpret_cast<CTCDRumble*>(&image)->CTCDRumble::OnInitialActivate();
        assert(step==3 && !deleted && image.definition==&current);
        assert(current.IVRefCount==2 && previous.IVRefCount==1 && parent.IVRefCount==1);
        bool live=(seed&6)==2;
        assert(triggered==unsigned(live) && quake==(seed&1) && rangeCalls==unsigned(live&&!image.global));
        assert(image.timer==(live?long(30*image.length):-1));
        image.definition=0;
        current.IVRefCount=parent.IVRefCount=previous.IVRefCount=0;
    }
    puts("007f1930_TEST PASS 8192 rumble activations");
}
