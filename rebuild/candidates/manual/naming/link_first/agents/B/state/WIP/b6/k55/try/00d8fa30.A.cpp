// NScript::CQ_HobbeCaveScript::CHobbeLeader::Main() -- Hobbe cave leader: takes scripting control, waits until it notices the hero, sounds the HOBBE_ALARM_CALL once for the cave (KingGruntedOrders), waits up to an 8-unit script timer or until hit, then attacks the hero and idles until terminated
// Leaf: Main
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D8FA30, 576 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, dtor 0x007E74D0, vtable 0x0127094C), CTimer ctor 0x00CD4450 / dtor 0x00CD4470 with SetTimer 89 /
//   GetTimer 90 on pDSTGame 0x0143E8F8, CCharString 0x0099EBF0 / 0x0099EAE0; GameCalls slots 7 NewScriptFrame,
//   8 StartScriptingEntity, 70 GetHero, 451 GiveThingBestEnemyTarget, 689 PlayCriteriaSoundOnThing; CScriptThing slots 16
//   IsAwareOfHero (+0x40) and 21 MsgIsHitBy (+0x54). Strings "HOBBE_ALARM_CALL" 0x012D59D0, "" 0x0122D70E.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it). CHobbeLeader
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14, PMasterData +0x18; CQ_HobbeCaveScript::KingGruntedOrders PDB +0x74 = retail +0x60
//   (quest-script base 0x14 smaller). The CTimer model is the landed CTimer::CTimer 0x00CD4450 (TimerIndex +0).
// Shape: generated script code (`if (IsActiveThreadTerminating()) return;` after every statement). CTimer keeps INLINE ctor/dtor
//   bodies: VC7.1 calls their out-of-line copies here yet, seeing the bodies, caches TimerIndex in ebp across the loop (a
//   declared-only ctor forces a reload; a named index local loads via eax). SetTime/GetTime are __forceinline.
#include "fable_compiler.h"
class CCharString;
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingAlive: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingAlive.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t) : Thing(t) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
namespace NScript {
}
class C2DCoordI;
class C2DVector;
class C3DVector;
class CCharString;
class CRGBColour;
class CRGBFloatColour;
class CRightHandedSet;
struct CScreenFilterSThingByPass;
class CScriptGameResourceObjectMovieBase;
class CScriptGameResourceObjectScriptedThingBase;
class CThing;
class CTimer;
class CWideString;
template<class T> class CArray;
class CCounter;
namespace std {template<class T> class allocator;template<class T> struct less;template<class A,class B>struct pair;template<class T,class A> class vector;template<class T,class A> class list;template<class T,class P,class A> class set;}
class CHeroLogBook { public: class CHeroLogBookEntry { public: typedef long ECategory; }; };
#include "engine/fable_nscript_forward.h"   // the PDB enums the row used typedef stand-ins for
#include "engine/CGameScriptInterfaceBase.h"
class CCharString { public:
 void* PStringData;
 CCharString(const char* text, long length = -1);   // 0x0099EBF0
 ~CCharString();                                    // 0x0099EAE0
};
struct CCountedPointerWords { void* Data; void* Info; CCountedPointerWords() : Data(0), Info(0) { } };
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CScriptGameResourceObjectScriptedThingBase : public CBaseObject { public:   // vtable 0x0127094C
 CCountedPointerWords PImp;
 CScriptGameResourceObjectScriptedThingBase() : CBaseObject(), PImp() { }
 virtual ~CScriptGameResourceObjectScriptedThingBase();   // 0x007E74D0
 bool IsValid() const;                                // 0x00CD23B9
 void Release();                                    // 0x00CD2770
};
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
struct CQ_HobbeCaveScript {
 unsigned char BaseState[0x60];
 bool KingGruntedOrders;                            // +0x60 (PDB +0x74)
};
class CEntityScriptBase
{
public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};

struct CHobbeLeader : public CEntityScriptBase {
 void* VTable; CGameScriptInterfaceBase* Game; CScriptThing Me;
 CQ_HobbeCaveScript* ParentClass;                   // +0x14
 void* PMasterData;                                 // +0x18
 void Main();
};
void CHobbeLeader::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)3)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 while (!Me.IsAwareOfHero()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (!ParentClass->KingGruntedOrders) {
  if (IsActiveThreadTerminating()) return;
  Game->PlayCriteriaSoundOnThing(Me, "HOBBE_ALARM_CALL");
  ParentClass->KingGruntedOrders = true;
 }
 CTimer timer;
 timer = 8;
 while (timer.GetTime() > 0) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (Me.MsgIsHitBy("")) {
   if (IsActiveThreadTerminating()) return;
   break;
  }
 }
 if (IsActiveThreadTerminating()) return;
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 handle.Release();
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}