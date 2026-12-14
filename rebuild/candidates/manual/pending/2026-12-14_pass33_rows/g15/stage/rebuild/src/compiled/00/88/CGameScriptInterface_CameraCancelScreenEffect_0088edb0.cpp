// Leaf: ?CameraCancelScreenEffect@CGameScriptInterface@@UBEXXZ
// CGameScriptInterface::CameraCancelScreenEffect() const @ 0x0088EDB0 -- the release build's empty script hook: `ret` (1 byte).
// Identity: Ego_r.pdb / FableWin.pdb ?CameraCancelScreenEffect@CGameScriptInterface@@UBEXXZ; CGameScriptInterface vftable 0x01260F0C
//   slot 420 (rebuild/manifest/rtti-vtables.tsv), declared in engine/CGameScriptInterface.h.
// Census fix (2026-12-14): the catalog entry was indented 6/10 spaces, so every regex reader of build_candidates.ps1 merged it into
//   0x00A77480's block and the row was never graded; it was written on a row-local class model
//   (candidates/game_script_interface_screen_effect_compiled.h). Re-authored on the shared header (the DisplayTime 0x0088E210 form).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
void CGameScriptInterface::CameraCancelScreenEffect() const
{
}
