// NScript::CV_BodyGuardScript::CBodyGuard::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor in place, then free the object when bit 0 is set
// Leaf: ??_GCBodyGuard@CV_BodyGuardScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5DE50.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_MAIN
#include "fable_string.h"
#include "engine/CV_BodyGuardScript.h"

namespace {
// Fidelity: scaffolding, not retail -- copies an object, so that the unit emits the vftable and with it the deleting destructor.
void* EmitScript(const NScript::CV_BodyGuardScript::CBodyGuard& other)
{
    return new NScript::CV_BodyGuardScript::CBodyGuard(other);
}
}
