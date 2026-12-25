// NScript::CQ_PrisonEscapeRescueMotherScript::CMotherTorture::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD6940, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00dd2f52 "MotherTorture" in 00dd2ce0; Alloc 00dd68a0; vtable 012dc108 slot 3; PDB ?GetParentScript@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00dd6940.
//   ?GetParentScript@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_PRISONESCAPERESCUEMOTHERSCRIPT_MOTHERTORTURE
#define FABLE_RETAIL_CQ_PRISONESCAPERESCUEMOTHERSCRIPT_MOTHERTORTURE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_PrisonEscapeRescueMotherScript.h"

CScriptBase* NScript::CQ_PrisonEscapeRescueMotherScript::CMotherTorture::GetParentScript() const
{
    return &ParentClass;
}
