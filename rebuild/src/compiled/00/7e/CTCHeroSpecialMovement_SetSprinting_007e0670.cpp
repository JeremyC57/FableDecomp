// CTCHeroSpecialMovement::SetSprinting(bool) -- starts sprinting only when the hero is not already sprinting and may sprint; stops it when set
// Leaf: ?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0670, oracle length 50 bytes.
// Callee: NCreatureMode::IsAvailableForHeroSprint @ 0x0085F470 (`__fastcall`, the parent thing in ecx).
// Shape: the argument byte and the Sprinting byte are both loaded before the first branch; the start path tests Sprinting (`jne` out),
//   asks the parent thing and stores 1 on success with its own `pop esi ; ret 4`; the stop path clears the byte only when it was set.
// engine/CTCHeroSpecialMovement.h (Ego_r.pdb = retail): ParentThing +0x04 (CTCBase), Sprinting +0x0C.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x007DC1C0 + FableWin.pdb 0x02772CC0 ?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z, the
//   spelling the retail caller binds at 0x007E0670 (call site 0x0062C499); was the same body on a made-up local view.
// Form: `inline` out of class on the shared header's declaration (opt-in FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING, declaration only),
//   emitted here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home",
//   the r16 / 0x008C3510 form). FrameUpdate 0x007E0750 emits the same copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING
#include "engine/CTCHeroSpecialMovement.h"
class CThing;
namespace NCreatureMode { bool __fastcall IsAvailableForHeroSprint(CThing const& thing); }   // 0x0085F470
inline void CTCHeroSpecialMovement::SetSprinting(bool sprinting)
{
    if (sprinting) {
        if (!Sprinting && NCreatureMode::IsAvailableForHeroSprint(*ParentThing))
            Sprinting = true;
    } else if (Sprinting)
        Sprinting = false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CTCHeroSpecialMovement::*SetSprintingPtr)(bool);
SetSprintingPtr AddressOfSetSprinting() { return &CTCHeroSpecialMovement::SetSprinting; }
}
