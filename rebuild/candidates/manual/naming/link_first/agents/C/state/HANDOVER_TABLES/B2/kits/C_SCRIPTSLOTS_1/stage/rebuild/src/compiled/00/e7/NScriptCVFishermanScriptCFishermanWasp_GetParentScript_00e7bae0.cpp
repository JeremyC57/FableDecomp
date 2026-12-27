// NScript::CV_FishermanScript::CFishermanWasp::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CFishermanWasp@CV_FishermanScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7BAE0, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e7b655 "FishermanWasp" in 00e7b4e0; Alloc 00e7ba40; vtable 012ea0ec slot 3; PDB ?GetParentScript@CFishermanWasp@CV_FishermanScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e7bae0.
//   ?GetParentScript@CFishermanWasp@CV_FishermanScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMANWASP
#define FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMANWASP_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_FishermanScript.h"

CScriptBase* NScript::CV_FishermanScript::CFishermanWasp::GetParentScript() const
{
    return &ParentClass;
}
