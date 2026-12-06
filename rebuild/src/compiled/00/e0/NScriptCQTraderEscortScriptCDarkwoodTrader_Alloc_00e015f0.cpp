// NScript::CQ_TraderEscortScript::CDarkwoodTrader::Alloc(parent, data, me) -- entity-script factory: new CDarkwoodTrader(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E015F0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x40 = sizeof(CDarkwoodTrader)), the out-of-line ctor 0x00E01670 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00E01670 defines ??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb + FableWin.pdb).
// Model: engine/CQ_TraderEscortScript.h, add-only opt-in FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_ALLOC_INCLASS: Alloc defined in the class (coordinator ruling, NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581
//   nested entity-script Allocs inline; AUTH30 R2 / nf88 form, agent BEH4 redo of BEH3 b3). The anonymous-namespace helper only takes its address so
//   the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_CTOR
#define FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_ALLOC_INCLASS
#include "engine/CQ_TraderEscortScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_TraderEscortScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_TraderEscortScript::CDarkwoodTrader::Alloc; }
}