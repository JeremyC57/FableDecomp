// NScript::CV_TravellingHeroesScript::CTH_SnowTroll::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the entrance and the exit thing, the base), then free the object when bit 0 is set
// Leaf: ??_GCTH_SnowTroll@CV_TravellingHeroesScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE1BE0.
// Name: slot 0 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_TravellingHeroesScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_VIRTUALS
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_TravellingHeroesScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(NScript::CV_TravellingHeroesScript& parent, CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CV_TravellingHeroesScript::CTH_SnowTroll(parent, game, me, 0);
}
}
