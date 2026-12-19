// NAnimationEvents::GetSoundEventManager() -- the sound animation-event manager (the counted pointer's object).
// Leaf: ?GetSoundEventManager@NAnimationEvents@@YIAAVCManager@1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F90C0.
// Name evidence: Ego_r.pdb 0x0071E740 + FableWin.pdb 0x023FAC40 ?GetSoundEventManager@NAnimationEvents@@YIAAVCManager@1@XZ (Ego_r / FableWin order Game, Sound = retail).
//   Was a stand-in global getter.
// TU (rule 3 pilot home 17 of 20, coordinator ruling 2026-12-19): the accessor is the inline body of
//   engine/NAnimationEvents_CManager.h (FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE), which retail expands in 0x006F9EE0 / 0x006FABF0
//   (their landed rows emit identical pick-any copies); this row emits the same pick-any copy, so the copies meet a pick-any home.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's inline accessor (the leaf only), so this object emits it as a
// pick-any COMDAT. The helper is internal to this TU (?A0x... namespace) and unreferenced.
typedef NAnimationEvents::CManager& (FABLE_FASTCALL *GetSoundEventManagerFunction)();
GetSoundEventManagerFunction ReferenceGetSoundEventManager()
{
    return &NAnimationEvents::GetSoundEventManager;
}
}
