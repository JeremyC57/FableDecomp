// NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the audience vector, the base), then free the object when bit 0 is set
// Leaf: ??_GCHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D732C0.
// Name: slot 0 of the entity class table (Ego_d); the class body is the shared engine/CQ_HangingTreeGoodScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CQ_HangingTreeGoodScript::CHTG_Executioner(game, me, 0);
}
}
