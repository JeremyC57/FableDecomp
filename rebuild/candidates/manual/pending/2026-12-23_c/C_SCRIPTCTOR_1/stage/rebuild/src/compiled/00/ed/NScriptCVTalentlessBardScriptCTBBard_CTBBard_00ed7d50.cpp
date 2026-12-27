// NScript::CV_TalentlessBardScript::CTB_Bard::CTB_Bard(CV_TalentlessBardScript& parent, CScriptDataBase* data, const CScriptThing& me) -- the talentless bard's entity script: entity-script base over the quest's interface and Me, the parent, the three lastRandomSpeech strings, and the master data last
// Leaf: ??0CTB_Bard@CV_TalentlessBardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ED7D50, 80 bytes, `ret 0Ch`; its only caller is the factory 0x00ED7CD0
//   (`push 2Ch`, CTB_Bard::Alloc), bound as "TB_Bard" at 0x00ED78E0.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CCharString::CCharString() @ 0x0099E4B0 (x3).
// Layout = Ego_r.pdb CTB_Bard (44 bytes, entity scripts keep their PDB offsets): CEntityScriptBase {vptr 0x012C3224,
//   Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, first_time_talked_to +0x1c, given_gold +0x1d (uninitialised),
//   lastRandomSpeech1..3 +0x20/+0x24/+0x28. Vtable 0x012F3494.
// Shape: the landed entity-script constructors (CDarkwoodTrader 0x00E01670): Game is a plain initialiser of the base stored
//   before the base vtable, ParentClass an initialiser, the strings follow, PMasterData is a body assignment stored last.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTB_BARD_DECLS
#define FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT_CTB_BARD_ALLOC_INCLASS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CV_TalentlessBardScript.h"

NScript::CV_TalentlessBardScript::CTB_Bard::CTB_Bard(CV_TalentlessBardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
