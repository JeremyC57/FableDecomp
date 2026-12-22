// NScript::CQ_OrchardFarmRaidScript::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD1F20.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CQ_OrchardFarmRaidScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CScriptBase* EmitScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQ_OrchardFarmRaidScript(data, game, 0);
}
}
