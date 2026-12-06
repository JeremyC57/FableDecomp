// NScript::CQ_OrchardFarmRaidScript::CTeamSpawn::Alloc(parent, data, me) -- entity-script factory: new CTeamSpawn(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CTeamSpawn@CQ_OrchardFarmRaidScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DCD0E0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x40 = sizeof(CTeamSpawn)), the out-of-line ctor 0x00DCD160 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTeamSpawn@CQ_OrchardFarmRaidScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00DCD160 defines ??0CTeamSpawn@CQ_OrchardFarmRaidScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb + FableWin.pdb).
// Model: engine/CQ_OrchardFarmRaidScript.h, add-only opt-in FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_ALLOC_INCLASS: Alloc defined in the class (coordinator ruling, NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581
//   nested entity-script Allocs inline; AUTH30 R2 / nf88 form, agent BEH4 redo of BEH3 b3). The anonymous-namespace helper only takes its address so
//   the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_ALLOC_INCLASS
#include "engine/CQ_OrchardFarmRaidScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_OrchardFarmRaidScript::CTeamSpawn::Alloc; }
}