// NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the two marker vectors, the base), then free the object when bit 0 is set
// Leaf: ??_GCPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D2D900.
// Name: slot 0 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_EndGameFocalSitesScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_ALLOC_INCLASS
#define FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameFocalSitesScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier(game, me, 0);
}
}
