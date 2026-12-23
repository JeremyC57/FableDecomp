// NScript::CQ_TraderConflictEvilScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory: `new CQ_TraderConflictEvilScript(data, game)` with the constructor inlined (registered at 0x00CD76B3 as "S_QTCE" / "Q_TraderConflictEvil")
// Leaf: ?Alloc@CQ_TraderConflictEvilScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DFA020, 92 bytes, static __fastcall (data in ecx, game in edx). PDB:
//   ?Alloc@CQ_TraderConflictEvilScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Callees: operator new 0x00BFEA1A (0x70 bytes), CScriptBase::CScriptBase 0x00CB8110, pDSTGame (0x0143E8F8)->RegisterTimer for ScreamOutTimer. Vtable 0x012DE6A4.
// Inline constructor: the empty AllCreatures vector (+0x48..+0x50) and ScreamOutTimer (+0x6C); the rest stays uninitialised.
// Layout: PDB (Ego_r) offsets minus 0x14 (the retail script base is 0x14 bytes smaller), STLport vectors 12 bytes (PDB 16).
// Model: the landed quest-script Alloc (NScript::CQ_HeroSoulsArenaScript::Alloc 0x00D80BA0): CLevelScriptBase<T> is the
//   `__declspec(novtable)` argument-carrying base (Game +0x40, MasterScriptData +0x44, stored before the class's own vtable
//   store), the CGameScriptInterface model is the landed 88-slot one (RegisterTimer = slot 87, +0x15C).
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// NF35: moved onto engine/CLevelScriptBase.h (+ engine/CScriptBase.h), as the landed sibling 0x00D68EA0 is; Alloc takes
//   CGameScriptInterfaceBase& (Ego_r + FableWin).
#include "engine/CLevelScriptBase.h"
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
class CScriptThing;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_TraderConflictEvilScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    std::vector<CScriptThing> AllCreatures;                  // +0x48
    long CounterID;                                     // +0x54
    long NumberSpawned;                                 // +0x58
    long InitialNumberInRegion;                         // +0x5c
    bool QuestStartScreened;                            // +0x60
    long NextTimeToSpawnGuards;                         // +0x64
    bool MissionSucceeded;                              // +0x68
    bool HeroAttackedBandit;
    bool PlayerEngaged;                                 // +0x6a
    CTimer ScreamOutTimer;                              // +0x6c
    CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* __fastcall Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
};
CScriptBase* __fastcall CQ_TraderConflictEvilScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_TraderConflictEvilScript(data, game);
}
}