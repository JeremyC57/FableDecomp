// NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment::CHenchmanRegionEntranceComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script constructor: CEntityScriptBase(*parent.Game, me), ParentClass = &parent, an empty HenchmanVector, then PMasterData = data
// Leaf: ??0CHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5F640, 67 bytes, thiscall, `ret 0Ch`, returns this.
// Identity (probable): stores the entity vtable 0x012E70E4 (after CEntityScriptBase's 0x012C3224); called only from the class's
//   Alloc (call at 0x00E5F5E1); second of the three henchman classes; its vtable's Main is the landed region-entrance comment 0x00E5F6B0. FableWin.pdb ??0CHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me).
// Shape (family K068, representative 0x00D73220): the PDB constructor: base and ParentClass in the init list, the STLport
//   vector's inline default constructor (three zero stores after the vtable store), PMasterData assigned in the body.
// Port (link names, 00E5FCE0): the row-local owner, vector and entity models are gone; the entity is the one of engine/CV_BodyGuardScript.h
//   (opt-in FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_ALLOC_INCLASS, as in the landed Alloc of this class). The unit now emits the class table with
//   retail's slots and the deleting destructor 0x00E5FCE0, which is an include row of this one.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // retail calls ~vector<CScriptThing> 0x008AC970
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_ALLOC_INCLASS
#include "engine/CV_BodyGuardScript.h"

NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment::CHenchmanRegionEntranceComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
