// NScript::CV_MayorsInvitationScript::CLadyGrey::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CLadyGrey@CV_MayorsInvitationScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB7950, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00eb6e5e "LadyGrey" in 00eb6d70; Alloc 00eb78b0; vtable 012f05f4 slot 3; PDB ?GetParentScript@CLadyGrey@CV_MayorsInvitationScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00eb7950.
//   ?GetParentScript@CLadyGrey@CV_MayorsInvitationScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_MAYORSINVITATIONSCRIPT_LADYGREY
#define FABLE_RETAIL_CV_MAYORSINVITATIONSCRIPT_LADYGREY_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_MayorsInvitationScript.h"

CScriptBase* NScript::CV_MayorsInvitationScript::CLadyGrey::GetParentScript() const
{
    return &ParentClass;
}
