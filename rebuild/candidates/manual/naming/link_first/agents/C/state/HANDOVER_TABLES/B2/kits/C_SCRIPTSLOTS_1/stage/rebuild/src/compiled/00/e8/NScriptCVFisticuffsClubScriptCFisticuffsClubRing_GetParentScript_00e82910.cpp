// NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E82910, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e82271 "FisticuffsClubRing" in 00e82220; Alloc 00e82870; vtable 012eb02c slot 3; PDB ?GetParentScript@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e82910.
//   ?GetParentScript@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSCLUBRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSCLUBRING_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_FisticuffsClubScript.h"

CScriptBase* NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::GetParentScript() const
{
    return &ParentClass;
}
