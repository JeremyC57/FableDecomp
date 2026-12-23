// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the two force fields, the base), then free the object when bit 0 is set
// Leaf: ??_GCEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE0EC0.
// Name: slot 0 of the entity class table (FableWin); the class body is the shared engine/CPersonalScript_GlobalThingsScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_VIRTUALS
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(NScript::CPersonalScript_GlobalThingsScript& parent, CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier(parent, game, me, 0);
}
}
