// NScript::CQ_AwakeningTheOracleScript::CNecropolisGate::Main() -- Necropolis gate guard: until the opening cutscene has played, warns the hero (a conversation line, re-armed by a 15-second timer) whenever he comes within 10 units; then, unless the opening Necropolis cutscene has already played, waits for the hero within 20 units of CUTSCENE_TRIGGER, removes the guard, plays the side- or front-entry intro cutscene (whichever entry the hero is nearer), teleports him to NorthernWastes2HSP, and idles
// Leaf: Main
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first); the local's flattened PImp_Data / PImp_Info reads are the header's by-value PImp (CCountedPointer<CScriptThing>) .Data / .Info (+0x04 / +0x08).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D00050, 1002 bytes (+ int3 padding).
// Callees: CTimer (inline ctor RegisterTimer 87 / dtor DeregisterTimer 88, out-of-line copy 0x00CD4470, SetTimer 89, GetTimer
//   90) on pDSTGame 0x0143E8F8, CCharString 0x0099EBF0 / 0x0099EAE0, CScriptThing dtor 0x004AA840,
//   IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF and GetDistanceBetweenThings
//   0x00CBE512 (__fastcall), CQ_AwakeningTheOracleScript::PlayCutscene(CCharString, bool) 0x00CFF9A0 (label
//   "Main_InitializeHeroMorphComponents" is wrong); GameCalls slots 7 NewScriptFrame, 70 GetHero, 72 GetThingWithScriptName,
//   108 RemoveThing, 364 AddNewConversation, 365 AddPersonToConversation, 366 AddLineToConversation, 472 EntityTeleportToThing.
// Data: "PretendGuard" 0x012C7A88, "TEXT_QST_B03_NECROPOLIS_BLOCKED" 0x012C82A8, "CUTSCENE_TRIGGER" 0x012C8294, "SIDE_ENTRY"
//   0x012C8288, "FRONT_ENTRY" 0x012C827C, "CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_SIDE" 0x012C8254,
//   "CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_FRONT" 0x012C8228, "NorthernWastes2HSP" 0x012C8214.
// Layout: entity-script model of the landed CHobbeLarder::Main 0x00D8F6D0 (GameCalls interface copied from it). CNecropolisGate
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14; CQ_AwakeningTheOracleScript is retail = Ego_r.pdb - 0x14: PlayedOpeningCS +0x49
//   (PDB +0x5d), PlayedOpeningNecroCS +0x65 (PDB +0x79).
#include "fable_compiler.h"
class CCharString;
struct CScriptThingImpl;
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
struct CScriptThingImpl {
 virtual void s00();
 virtual void s01();
 virtual void s02();
 virtual void s03();
 virtual void s04();
 virtual void s05();
 virtual void s06();
 virtual void s07();
 virtual void s08();
 virtual void s09();
 virtual void s10();
 virtual void s11();
 virtual void s12();
 virtual void s13();
 virtual void s14();
 virtual void s15();
 virtual void s16();
 virtual void s17();
 virtual void s18();
 virtual void s19();
 virtual void s20();
 virtual void s21();
 virtual void s22();
 virtual void s23();
 virtual void s24();
 virtual void s25();
 virtual void s26();
 virtual void s27();
 virtual void s28();
 virtual void s29();
 virtual void s30();
 virtual void s31();
 virtual void s32();
 virtual void s33();
 virtual void s34();
 virtual void s35();
 virtual void s36();
 virtual void s37();
 virtual void s38();
 virtual void s39();
 virtual void s40();
 virtual void s41();
 virtual void s42();
 virtual void s43();
 virtual void s44();
 virtual void s45();
 virtual void s46();
 virtual void s47();
 virtual void s48();
 virtual void s49();
 virtual void s50();
 virtual void s51();
 virtual void s52();
 virtual void s53();
 virtual void s54();
 virtual void s55();
 virtual void s56();
 virtual void s57();
 virtual void s58();
 virtual void s59();
 virtual void s60();
 virtual void s61();
 virtual void s62();
 virtual void s63();
 virtual void s64();
 virtual void s65();
 virtual void s66();
 virtual void s67();
 virtual void s68();
 virtual void s69();
 virtual void s70();
 virtual void s71();
 virtual void s72();
 virtual void s73();
 virtual void s74();
 virtual bool IsAlive() const;                     // slot 75 (+0x12c)
};
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
#include "engine/CGameScriptInterface.h"
namespace NScript {
class CPredicateBase { public:virtual bool operator()()const=0;virtual CPredicateBase* Clone()const=0;virtual ~CPredicateBase(){}};
class CIsThingAlive:public CPredicateBase { public:
 CScriptThing Thing;
 FABLE_FORCEINLINE CIsThingAlive(const CScriptThing& t):Thing(t){}
 virtual bool operator()()const;virtual CPredicateBase* Clone()const;
 ~CIsThingAlive(){}
};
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
#include "engine/fable_nscript_forward.h"   // the PDB enums (ECameraOp, EScriptAIPriority, ...)
#include "engine/fable_nscript_forward.h"   // the PDB enums the row used typedef stand-ins for
#include "engine/CGameScriptInterfaceBase.h"
class CCharString { public:
 void* PStringData;
 CCharString(const char* text, long length = -1);   // 0x0099EBF0
 ~CCharString();                                    // 0x0099EAE0
};
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
#define FABLE_RETAIL_NSCRIPT
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
float __fastcall GetDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);              // 0x00CBE512
namespace NScript {
class CQ_AwakeningTheOracleScript { public:
 unsigned char BaseState[0x49];
 bool PlayedOpeningCS;                              // +0x49 (PDB +0x5d)
 unsigned char _pad4a[0x65 - 0x4a];
 bool PlayedOpeningNecroCS;                         // +0x65 (PDB +0x79)
 void PlayCutscene(CCharString name, bool wait);    // 0x00CFF9A0
};
}
using NScript::CQ_AwakeningTheOracleScript;
class CEntityScriptBase
{
public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
};

struct CNecropolisGate : public CEntityScriptBase {
 void* VTable; CGameScriptInterfaceBase* Game; CScriptThing Me;
 CQ_AwakeningTheOracleScript* ParentClass;          // +0x14
 void* PMasterData;                                 // +0x18
 void Main();
};
void CNecropolisGate::Main()
{
 CTimer timer;
 CScriptThing guard = Game->GetThingWithScriptName("PretendGuard");
 while (!ParentClass->PlayedOpeningCS) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (timer.GetTime() == 0 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f)) {
   if (IsActiveThreadTerminating()) return;
   long conversation = Game->AddNewConversation(guard, false, false);
   Game->AddPersonToConversation(conversation, Game->GetHero());
   Game->AddLineToConversation(conversation, "TEXT_QST_B03_NECROPOLIS_BLOCKED", false, guard, Game->GetHero());
   timer = 15;
  }
 }
 if (IsActiveThreadTerminating()) return;
 if (!ParentClass->PlayedOpeningNecroCS) {
  if (IsActiveThreadTerminating()) return;
  CScriptThing trigger = Game->GetThingWithScriptName("CUTSCENE_TRIGGER");
  while (!IsDistanceBetweenThingsUnder(trigger, Game->GetHero(), 20.0f)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->RemoveThing(guard, false, true);
  bool sideEntry = GetDistanceBetweenThings(Game->GetHero(), Game->GetThingWithScriptName("SIDE_ENTRY"))
                 < GetDistanceBetweenThings(Game->GetHero(), Game->GetThingWithScriptName("FRONT_ENTRY"));
  if (sideEntry) {
   if (IsActiveThreadTerminating()) return;
   ParentClass->PlayCutscene("CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_SIDE", true);
  }
  else {
   if (IsActiveThreadTerminating()) return;
   ParentClass->PlayCutscene("CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_FRONT", true);
  }
  ParentClass->PlayedOpeningNecroCS = true;
  Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("NorthernWastes2HSP"), false);
 }
 while (true) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
}