// NScript::CV_BodyGuardScript::CHenchmanRegionExitComment::CHenchmanRegionExitComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script constructor: CEntityScriptBase(*parent.Game, me), ParentClass = &parent, an empty HenchmanVector, then PMasterData = data
// Leaf: ??0CHenchmanRegionExitComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5F880, 67 bytes, thiscall, `ret 0Ch`, returns this.
// Identity (probable): stores the entity vtable 0x012E7100 (after CEntityScriptBase's 0x012C3224); called only from the class's
//   Alloc (call at 0x00E5F821); third of the three henchman classes (vtable Main 0x00E5F8F0, the region-comment twin of 0x00E5F6B0). FableWin.pdb ??0CHenchmanRegionExitComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me).
// Shape (family K068, representative 0x00D73220): the PDB constructor: base and ParentClass in the init list, the STLport
//   vector's inline default constructor (three zero stores after the vtable store), PMasterData assigned in the body.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_ALLOC_INCLASS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_BodyGuardScript.h"

NScript::CV_BodyGuardScript::CHenchmanRegionExitComment::CHenchmanRegionExitComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
