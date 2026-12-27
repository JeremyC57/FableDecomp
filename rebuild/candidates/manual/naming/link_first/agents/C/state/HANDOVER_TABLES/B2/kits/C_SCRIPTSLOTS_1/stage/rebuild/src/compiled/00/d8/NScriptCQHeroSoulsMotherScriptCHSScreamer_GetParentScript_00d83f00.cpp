// NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D83F00, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00d83687 "HS_Screamer" in 00d835d0; Alloc 00d83e60; vtable 012d477c slot 3; PDB ?GetParentScript@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00d83f00.
//   ?GetParentScript@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HEROSOULSMOTHERSCRIPT_CHS_SCREAMER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HeroSoulsMotherScript.h"

CScriptBase* NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::GetParentScript() const
{
    return &ParentClass;
}
