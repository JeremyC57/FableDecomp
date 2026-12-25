// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB3D00, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00eaeb31 "MurderTwistAssassin" in 00eaea20; Alloc 00eb3c60; vtable 012f00bc slot 3; PDB ?GetParentScript@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00eb3d00.
//   ?GetParentScript@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_MurderTwistFinalScript.h"

CScriptBase* NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::GetParentScript() const
{
    return ParentClass;
}
