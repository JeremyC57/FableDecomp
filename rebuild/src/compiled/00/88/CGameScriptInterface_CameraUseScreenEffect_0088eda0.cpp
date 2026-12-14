// Leaf: ?CameraUseScreenEffect@CGameScriptInterface@@UBEXMMM@Z
// CGameScriptInterface::CameraUseScreenEffect(float, float, float) const @ 0x0088EDA0 -- the release build's empty script hook:
//   `ret 0Ch` (3 bytes; the three float arguments are popped, none read).
// Identity: Ego_r.pdb / FableWin.pdb ?CameraUseScreenEffect@CGameScriptInterface@@UBEXMMM@Z; CGameScriptInterface vftable 0x01260F0C
//   slot 419 (rebuild/manifest/rtti-vtables.tsv), declared in engine/CGameScriptInterface.h.
// Census fix (2026-12-14): the catalog entry was indented 6/10 spaces, so every regex reader of build_candidates.ps1 merged it into
//   0x00A77480's block and the row was never graded; it was written on a row-local class model
//   (candidates/game_script_interface_screen_effect_compiled.h). Re-authored on the shared header (the DisplayTime 0x0088E210 form).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
void CGameScriptInterface::CameraUseScreenEffect(float effectIntensity, float fadeInDuration, float fadeOutDuration) const
{
    (void)effectIntensity;
    (void)fadeInDuration;
    (void)fadeOutDuration;
}
