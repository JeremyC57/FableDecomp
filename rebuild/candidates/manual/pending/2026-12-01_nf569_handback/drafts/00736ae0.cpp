// CTCCombat::FrameUpdate() -- per-frame combat update: tick the combat timers, refresh the usable melee abilities, update the flourish particles
// Leaf: ?FrameUpdate@CTCCombat@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00736AE0, length 23 bytes, `jmp` tail. Identity: CTCCombat vtable 0x0126724C
// slot 9 (rtti-vtables.tsv) -- slot 9 is FrameUpdate across the CTC family (landed CTCHeroStats 0x0057D5A0, CTCRotate
// 0x0072A570, CTCPhysicsBase 0x006AFD60 ...).
// Callees: CTCCombat::UpdateCombatTimers @ 0x007339E0, UpdateUsableMeleeCombatAbilities @ 0x00736590,
// UpdateFlourishParticles @ 0x00736760 (Ego_r.pdb / FableWin.pdb private AAE spellings).
// NF569 probe: engine/CTCCombat.h retail branch with ABILITYLIST and the FRAMEUPDATE opt-in (header lane, F569) in place of the
//   CTCCombat_Methods carrier; the self is the Ego_r / FableWin private virtual ?FrameUpdate@CTCCombat@@EAEXXZ.
// Shape: three thiscalls on `this` (kept in esi), the last becomes the tail jmp.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ABILITYLIST
#define FABLE_RETAIL_CTCCOMBAT_FRAMEUPDATE
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
void CTCCombat::FrameUpdate()
{
    UpdateCombatTimers();
    UpdateUsableMeleeCombatAbilities();
    UpdateFlourishParticles();
}
