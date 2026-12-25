// NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA0A90, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e9fd81 "KGG_SurpriseBalverine" in 00e9fcd0; Alloc 00ea09f0; vtable 012edb5c slot 3; PDB ?GetParentScript@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00ea0a90.
//   ?GetParentScript@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE
#define FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_KnotholeGladeGatesScript.h"

CScriptBase* NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::GetParentScript() const
{
    return &ParentClass;
}
