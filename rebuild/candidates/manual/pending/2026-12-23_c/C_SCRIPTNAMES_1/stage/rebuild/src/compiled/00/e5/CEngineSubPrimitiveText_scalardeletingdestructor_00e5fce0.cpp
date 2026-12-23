// NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the henchman vector, the base), then free the object when bit 0 is set
// Leaf: ??_GCHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5FCE0.
// Name: slot 0 of the entity class table (Ego_d); the class body is the shared engine/CV_BodyGuardScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_ALLOC_INCLASS
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_BodyGuardScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment(game, me, 0);
}
}
