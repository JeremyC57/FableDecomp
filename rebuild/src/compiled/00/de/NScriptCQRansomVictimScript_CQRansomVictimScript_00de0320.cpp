// NScript::CQ_RansomVictimScript::CQ_RansomVictimScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, own vtable, the enemy-name string, the NPC comment timer and five empty scripted-thing handles
// Leaf: ??0CQ_RansomVictimScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Naming wave 18: landed with the (void*, CGameScriptInterface*) parameter pair as (CScriptDataBase*, CGameScriptInterface&); respelled on the PDB constructor
//   (CScriptDataBase*, CGameScriptInterfaceBase&) -- name-only (one pushed pointer each, Game = Ego_r CLevelScriptBase<T>::Game).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DE0320, length 182 bytes, `ret 8`; vtable 0x012DCE70; built by the factory
// 0x00DEBC60 (registered as "S_QRV", `push 0BCh` = Ego_r.pdb 0xd0 - 0x14).
// Callees: CScriptBase() 0x00CB8110, CCharString() 0x0099E4B0, CBaseObject() 0x0099A380 (each handle's root), and
// pDSTGame (0x0143E8F8) RegisterTimer (slot 87) for the inline CTimer ctor.
// Layout (Ego_r.pdb - 0x14): ActiveEnemyName +0x64, NPCCommentTimer +0x68, seh_Guard +0x6c, seh_Father +0x7c, seh_Victim
// +0x8c, seh_Brother +0x9c, seh_Ransommer +0xac (CScriptGameResourceObjectScriptedThingBase, vtable 0x0127094C, 16 bytes).
// Shape: the two argument words come from the inline `__declspec(novtable)` intermediate base and are stored before the
// derived vtable; the handles' inline ctors run on `lea edi,[esi+N]` and zero their counted pointers from one ebx.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
class CCharString { public:                                     // 4 bytes: the shared string block pointer
    void* PStringData;
    CCharString();                                       // 0x0099E4B0
    CCharString(const char* text, long length = -1);     // 0x0099EBF0
    ~CCharString();                                      // 0x0099EAE0
};
void operator delete(void* p);                           // 0x00BFE9BC (MSVCR71)

#include "engine/CCountedPointer.h"


// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingConscious: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingConscious.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
using NScript::CIsThingConscious;

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)

#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CScriptDataBase;

// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"

struct __declspec(novtable) CQuestScriptBase : CScriptBase {   // the argument pair stored before the derived vtable
    CGameScriptInterfaceBase* GSI;                           // +0x40
    CScriptDataBase*      Data;                          // +0x44
    CQuestScriptBase(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CScriptBase(), GSI(&game), Data(data) {}
};

extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)

// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

namespace NScript {
class CQ_RansomVictimScript : public CQuestScriptBase {
public:        // vtable 0x012DCE70
    bool QuestStartScreened;                             // +0x48
    bool MissionSucceeded;                               // +0x49
    bool MissionFailed;                                  // +0x4a
    bool RescuedVictim;                                  // +0x4b
    bool RansommerDied;                                  // +0x4c
    bool RansomHelperStarted;                            // +0x4d
    bool RansomHelperSpoken;                             // +0x4e
    bool ExtraAssistanceGiven;                           // +0x4f
    bool RansomHelpersAttacked;                          // +0x50
    bool ToldGuardToWaitOutside;                         // +0x51
    bool EnteredNewRegion;                               // +0x52
    bool ThanksCutsceneStarting;                         // +0x53
    long HitChief;                                       // +0x54
    long HitEvilBrotherAndProtection;                    // +0x58
    bool SomeoneDealingWithBeingHit;                     // +0x5c
    long KidnappersKilled;                               // +0x60
    CCharString ActiveEnemyName;                         // +0x64
    CTimer NPCCommentTimer;                              // +0x68
    CScriptGameResourceObjectScriptedThingBase seh_Guard;      // +0x6c
    CScriptGameResourceObjectScriptedThingBase seh_Father;     // +0x7c
    CScriptGameResourceObjectScriptedThingBase seh_Victim;     // +0x8c
    CScriptGameResourceObjectScriptedThingBase seh_Brother;    // +0x9c
    CScriptGameResourceObjectScriptedThingBase seh_Ransommer;  // +0xac
    
    CQ_RansomVictimScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
};
} // namespace NScript
using NScript::CQ_RansomVictimScript;

NScript::CQ_RansomVictimScript::CQ_RansomVictimScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CQuestScriptBase(data, game)
{
}