// NScript::CV_FisticuffsClubScript::CRingFighter::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CRingFighter@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E83820, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e8239c "RingFighter" in 00e82220; Alloc 00e83780; vtable 012eb0dc slot 3; PDB ?GetParentScript@CRingFighter@CV_FisticuffsClubScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e83820.
//   ?GetParentScript@CRingFighter@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CRINGFIGHTER
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CRINGFIGHTER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_FisticuffsClubScript.h"

CScriptBase* NScript::CV_FisticuffsClubScript::CRingFighter::GetParentScript() const
{
    return &ParentClass;
}
