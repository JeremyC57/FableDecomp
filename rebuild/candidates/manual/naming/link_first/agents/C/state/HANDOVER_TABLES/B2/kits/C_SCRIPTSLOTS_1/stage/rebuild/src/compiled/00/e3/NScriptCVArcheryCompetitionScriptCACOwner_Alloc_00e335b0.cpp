// NScript::CV_ArcheryCompetitionScript::CAC_Owner::Alloc(CV_ArcheryCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "AC_Owner" binding: new CAC_Owner(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CAC_Owner@CV_ArcheryCompetitionScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E335B0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CAC_Owner@CV_ArcheryCompetitionScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CV_ArcheryCompetitionScript::Main 0x00E32540 (slot 2 of the script vtable 0x012E2EE4, which the "V_ArcheryCompetition" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CV_ArcheryCompetitionScript> record named "AC_Owner" (site 0x00E325A6).
//   Was landed as _global::Create_CVtable_012e30f8 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x24 = sizeof(CAC_Owner), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CAC_Owner 0x012E30F8.
// Layout: Ego_r.pdb CV_ArcheryCompetitionScript::CAC_Owner (36 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, lastRandomSpeechIdx1 +0x1C, lastRandomSpeechIdx2 +0x20.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_CAC_OWNER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_ArcheryCompetitionScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_ArcheryCompetitionScript::CAC_Owner::Alloc(CV_ArcheryCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CAC_Owner(parent, data, me));
}
