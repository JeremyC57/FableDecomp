// NScript::CQ_NewOakValeIntroScript::Init() -- reset the Oakvale-intro quest state (flags, deed counters, the talk timer, the bully health readout) and fill the eight villager-speech vectors with their TEXT_QST_048 identifiers
// Inferred: Init is the in-class body of engine/CQ_NewOakValeIntroScript.h (FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE; FableWin
//   register_scripts.obj marks Init and the ctor 0x00DAAC00 inline, EXTRA_RULES 2026-11-27 R1/R2: ctor + Alloc in the same TU, nf88 helper).
// Leaf: ?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DAADD0, 3306 bytes, plain `ret`.
// Identity: slot 3 of the CQ_NewOakValeIntroScript vtable 0x012D7A28 (the landed ctor 0x00DAAC00 stores it; slot 1 RegisterMain
//   0x00DAACE0, slot 2 Main 0x00DABAC0, slot 4 OnPersist 0x00DAADA0), and Ego_r.pdb / FableWin.pdb both list
//   ?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ. Catalog "Script_Villager_Reputation_Dialog" was a placeholder.
// Callees: pDSTGame (0x0143E8F8) slot 89 SetTimer through the inline CTimer::operator=(long); CCharString::CCharString(const char*,
//   long) 0x0099EBF0, ~CCharString 0x0099EAE0, the copy ctor 0x0099EC30 (inside the expanded _Construct), the out-of-line
//   std::_Construct<CCharString,CCharString> 0x0044B110 (__fastcall) and vector<CCharString>::_M_insert_overflow 0x00433530.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ALLOC_DECLS
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
extern CGameScriptInterfaceBase* pDSTGame;                            // 0x0143E8F8
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
#include "engine/CQ_NewOakValeIntroScript.h"

// Fidelity: scaffolding, not retail (EXTRA_RULES 2026-11-27 R2, nf88 form): take the script Alloc's address so the ctor, the script
// vtable and the in-class Init are emitted in this one-row TU.
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_NewOakValeIntroScript::Alloc; }
}
