// NScript::CV_FisticuffsClubScript::CFisticuffsMember::CFisticuffsMember(CV_FisticuffsClubScript& parent, CScriptDataBase* data, const CScriptThing& me) -- a fisticuffs-club member's entity script: entity-script base over the quest's interface and Me, the parent, the ShoutTimer, the cheer/boo strings, and the master data last
// Leaf: ??0CFisticuffsMember@CV_FisticuffsClubScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E83920, 89 bytes (+ int3 padding), `ret 0Ch`; its only caller is the
//   factory 0x00E838A0 (`push 30h`, CFisticuffsMember::Alloc), bound as "FisticuffsMember" at 0x00E822D4.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, pDSTGame (0x0143E8F8)->RegisterTimer
//   (slot 87, +0x15C) for ShoutTimer, CCharString::CCharString() @ 0x0099E4B0 (x2).
// Layout = Ego_r.pdb CFisticuffsMember (48 bytes, entity scripts keep their PDB offsets): CEntityScriptBase {vptr
//   0x012C3224, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, PerformingCheerOrBoo +0x1c, FC_Status +0x20 (both
//   uninitialised), ShoutTimer +0x24, CheerName +0x28, BooName +0x2c. Vtable 0x012EB0F8.
// Shape: the landed entity-script constructors (CDarkwoodTrader 0x00E01670): Game is a plain initialiser of the base stored
//   before the base vtable, the derived vtable precedes ParentClass, the timer asks the interface for an index, the strings
//   follow, PMasterData is a body assignment stored last. The interface model is the landed 88-slot one.
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_FisticuffsClubScript.h"
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

NScript::CV_FisticuffsClubScript::CFisticuffsMember::CFisticuffsMember(CV_FisticuffsClubScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
