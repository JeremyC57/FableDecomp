// NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9C600, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00d9a3c4 "OrchardFarmFarmer" in 00d9a190; Alloc 00d9c560; vtable 012d6b64 slot 3; PDB ?GetParentScript@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00d9c600.
//   ?GetParentScript@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
// Class: the shared class model in engine/CQ_HobbeToothContestScript.h (the pass33 header that the landed Alloc row also includes); no local class or counted-pointer stand-in. (pass33 respell, 2026-12-19)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CQ_HobbeToothContestScript.h"

CScriptBase* NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::GetParentScript() const
{
    return &ParentClass;
}
