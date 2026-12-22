// NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DEF730.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/NScript_CQ_SecretPassageScript.h"

namespace {
// Fidelity: scaffolding, not retail -- copies an object, so that the unit emits the vftable and with it the deleting destructor.
void* EmitScript(const NScript::CQ_SecretPassageScript::CSP_UndeadTrigger& other)
{
    return new NScript::CQ_SecretPassageScript::CSP_UndeadTrigger(other);
}
}
