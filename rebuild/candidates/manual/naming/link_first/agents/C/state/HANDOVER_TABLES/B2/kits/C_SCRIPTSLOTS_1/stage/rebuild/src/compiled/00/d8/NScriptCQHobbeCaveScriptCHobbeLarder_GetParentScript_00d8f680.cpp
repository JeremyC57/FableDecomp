// NScript::CQ_HobbeCaveScript::CHobbeLarder::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CHobbeLarder@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D8F680, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00d8e00b "HobbeLarder" in 00d8dd10; Alloc 00d8f5e0; vtable 012d5998 slot 3; PDB ?GetParentScript@CHobbeLarder@CQ_HobbeCaveScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00d8f680.
//   ?GetParentScript@CHobbeLarder@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeCaveScript.h"

CScriptBase* NScript::CQ_HobbeCaveScript::CHobbeLarder::GetParentScript() const
{
    return &ParentClass;
}
