// CScriptDef::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCScriptDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29510.
// Identity: slot 0 of the class table 0x012FB5C8, which the landed constructor 0x00F28F90 stores; Ego_r.pdb and FableWin.pdb list the function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE   // compiler-generated ~CParentDefClassBase (Codex FABLE_RETAIL_UI_DEF_DTOR folded into the class branch)
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_STLPORT_HTTP
#define FABLE_RETAIL_CSCRIPTDEF_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CScriptDef.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CDefClassBase* EmitDef()
{
    return new CScriptDef(static_cast<CScriptDef::EmitVftable*>(0));
}
}
