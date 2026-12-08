// CGameCameraManager::PushSpecialCameraMode -- cycle the configured special camera definitions.
// Leaf: ?PushSpecialCameraMode@CGameCameraManager@@QAEXXZ
// Port (NFB13 run cam2, acctB_b12b14 / F-NFB12-1, T3 nf295): the callees now bind their PDB spellings, the body unchanged: the pending mode is
//   engine/CCountedPointer.h's CCountedPointer<NCameraModes::CBase> (Reset declared only, FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL), so
//   0x0069C2F0 binds ?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z (Ego_r + FableWin; was the stand-in
//   ?Reset@CCameraModePointer@@QAEXPAUCCameraMode@@@Z), and 0x0084D270 binds ?AllocMain@CBaseInit@NCameraModes@@QBEPAVCBase@2@AAVCGameCameraManager@@
//   ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z (Ego_r + FableWin; was the stand-in ?AllocMain@CCameraBaseInit@@..). CCameraDefPointer is a row-local
//   CDefPointer<const CCameraModeDef> with the same inline members. The registered-mode map lookup 0x0069CF90 keeps HEAD's model.
//   The sound helper 0x00698A30 is the anonymous-namespace ?PlayCameraSoundThroughObservedThing@?A0x..@@YIXPBVCThing@@ABVCCameraManagerDef@@
//   ABVCCharString@@@Z (Ego_r 0x006BF770 / FableWin 0x021F4E20, as the landed 0x00698B50; was the global stand-in spelling).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#define CGameCameraManager CGameCameraManagerDonor
#define CCameraManagerDef CCameraManagerDefDonor
#define CCameraModeDef CCameraModeDefDonor
#define CThing CThingDonor
#include "engine/CGameCameraManager.h"
#include "engine/_quarantine/CCameraManagerDef.h"
#include "engine/_quarantine/CCameraModeDef.h"
#include "engine/_quarantine/CThing.h"
#undef CGameCameraManager
#undef CCameraManagerDef
#undef CCameraModeDef
#undef CThing
#include "engine/CWorld.h"
#include "engine/CIVCountedPointeeBase.h"
#include "fable_string.h"
struct CCameraNativeDef:CIVCountedPointeeBase {void AddReference()const{++const_cast<CCameraNativeDef*>(this)->IVRefCount;}void ReleaseReference()const{CCameraNativeDef* t=const_cast<CCameraNativeDef*>(this);--t->IVRefCount;if(!t->IVRefCount){typedef void(CCameraNativeDef::*F)()const;(t->*static_cast<const F*>(t->__vftable)[1])();}}};
class CCameraModeDef:public CCameraNativeDef { public:unsigned char BeforeMode[0x34];long CameraMode;}; //native3C vs donor40
class CCameraManagerDef { public:unsigned char BeforeModes[0x54];int InitialMode,ZTargetMode,ProjectileWeaponMode;}; //native58/5C vs donor64/68
template<class T> class CDefPointer { public:T* Object;CDefPointer():Object(0){}CDefPointer(const CDefPointer& p):Object(p.Object){if(Object)Object->AddReference();}~CDefPointer(){if(Object)Object->ReleaseReference();}};
typedef CDefPointer<const CCameraModeDef> CCameraDefPointer;
// Quarantined manager header internally contradicts sizeof1/vptr4; declaration-only view.
class CGameDefinitionManager { public:bool GetDef(long,CCameraDefPointer*);}; //56D0C0
namespace NCameraModes {class CBase;}
struct CCameraModeOwner {unsigned References;void(__fastcall* Destroy)(void*);void* Data;};
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"
struct CCameraScript {void* Vtable;bool IsFinished()const{typedef bool(CCameraScript::*F)()const;return(this->*static_cast<const F*>(Vtable)[2])();}};
struct CCameraScriptPointer {CCameraScript* Data;CCameraModeOwner* Info;};
class CThing { public:unsigned char BeforeDeleted[0x91];unsigned char Deleted;};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CCameraObservedPointer {void* Vtable;void* Info;}; //A01B50
struct CCameraDefArray {CCameraDefPointer* Begin;CCameraDefPointer* End;CCameraDefPointer* Capacity;};
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing*,const CCameraManagerDef&,const CCharString&); } //698A30 (anonymous namespace, Ego_r + FableWin)
class CGameCameraManager;
namespace NCameraModes {class CBaseInit { public:CBase* AllocMain(CGameCameraManager&,const CDefPointer<const CCameraModeDef>&)const;};} //84D270
struct CCameraInitPointer {NCameraModes::CBaseInit* Data;CCameraModeOwner* Info;NCameraModes::CBaseInit* operator->()const{return Data;}};
struct CCameraRegisteredValue {int Key;CCameraInitPointer Second;};
struct CCameraRegisteredEntry {unsigned Color;CCameraRegisteredEntry* Parent;CCameraRegisteredEntry* Left;CCameraRegisteredEntry* Right;CCameraRegisteredValue Value;};
// Actual STL tree iterator copy constructor: fablewin02206D80; destructor021F65B0.
// Native one-pointer projection excludes donor iterator debugging machinery.
struct CCameraRegisteredIterator {CCameraRegisteredEntry* Node;explicit CCameraRegisteredIterator(CCameraRegisteredEntry* p):Node(p){}CCameraRegisteredIterator(const CCameraRegisteredIterator& x):Node(x.Node){}~CCameraRegisteredIterator(){}CCameraRegisteredValue* operator->()const{return &Node->Value;}};
namespace NCameraModes {enum EMode {}; } //real map key enum; mode definition stores long
struct CCameraRegisteredMap {unsigned char State[12];CCameraRegisteredIterator Find(const NCameraModes::EMode&);}; //69CF90
class CGameCameraManager { public:
 CGameCameraManager(const CWorld&); //actual PDB13517
 unsigned char Prefix[0x74];CWorld* World;unsigned char CamTools[0x20];CCountedPointer<NCameraModes::CBase> CurrentMode,PendingMode;
 unsigned char BeforeScripts[0x2c];CCameraScriptPointer CurrentScript,PendingScript;unsigned char BeforeObserved[0x1c];CCameraObservedPointer Observed;
 CCameraDefArray CameraList;CCameraDefPointer* CameraIndex;CCameraDefPointer* InitialIndex;CCameraDefArray SpecialList;CCameraDefPointer* SpecialIndex;
 bool UsingCameraManually,BlockModeChange;unsigned char Pad[2];void* ManagerSet;CCameraManagerDef* PDef;CCameraRegisteredMap RegisteredModes;
 void PreparePendingMode(CCameraDefPointer); //698840
 void SetCameraMode(CCountedPointer<NCameraModes::CBase>); //697E20
 void PushSpecialCameraMode();
};
#ifdef _MSC_VER
typedef char NativeObserved100[offsetof(CGameCameraManager,Observed)==0x100?1:-1];
typedef char NativeRegistered138[offsetof(CGameCameraManager,RegisteredModes)==0x138?1:-1];
typedef char NativeEntryData14[offsetof(CCameraRegisteredEntry,Value)+offsetof(CCameraRegisteredValue,Second)==0x14?1:-1];
typedef char NativeDef134[offsetof(CGameCameraManager,PDef)==0x134?1:-1];
#endif
void CGameCameraManager::PushSpecialCameraMode(){
 BlockModeChange=false;UsingCameraManually=true;
 if(((CThing const*)((CBaseIntelligentPointer*)&Observed)->GetPItem())&&!(((CThing const*)((CBaseIntelligentPointer*)&Observed)->GetPItem())->Deleted&1)&&!PendingScript.Data&&(!CurrentScript.Data||CurrentScript.Data->IsFinished())){
 {CCharString sound("PUSH_SPECIALITY_CAMERA_MODE",-1);const CCameraManagerDef& def=*PDef;PlayCameraSoundThroughObservedThing(((CThing const*)((CBaseIntelligentPointer*)&Observed)->GetPItem()),def,sound);}
 CCameraDefPointer mode=*SpecialIndex++;
 if(SpecialIndex==SpecialList.End)SpecialIndex=SpecialList.Begin;
 CCameraRegisteredIterator entry=RegisteredModes.Find(static_cast<NCameraModes::EMode>(mode.Object->CameraMode));
 PendingMode.Reset(entry->Second->AllocMain(*this,mode));
 }
}