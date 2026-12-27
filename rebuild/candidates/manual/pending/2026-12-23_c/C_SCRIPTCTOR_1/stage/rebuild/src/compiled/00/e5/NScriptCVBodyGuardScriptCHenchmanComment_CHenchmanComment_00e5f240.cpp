// NScript::CV_BodyGuardScript::CHenchmanComment::CHenchmanComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script constructor: CEntityScriptBase(*parent.Game, me), ParentClass = &parent, an empty HenchmanVector, then PMasterData = data
// Leaf: ??0CHenchmanComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5F240, 67 bytes, thiscall, `ret 0Ch`, returns this.
// Identity (probable): stores the entity vtable 0x012E70C8 (after CEntityScriptBase's 0x012C3224); called only from the class's
//   Alloc (call at 0x00E5F1E1); first of the three CV_BodyGuardScript henchman entity classes (Ego_r.pdb CHenchmanComment / CHenchmanRegionEntranceComment / CHenchmanRegionExitComment, each with HenchmanVector after PMasterData; FableWin.pdb lists their constructors in this order); its vtable's Main is the landed time-based chatter 0x00E5F2B0. FableWin.pdb ??0CHenchmanComment@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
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

NScript::CV_BodyGuardScript::CHenchmanComment::CHenchmanComment(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
