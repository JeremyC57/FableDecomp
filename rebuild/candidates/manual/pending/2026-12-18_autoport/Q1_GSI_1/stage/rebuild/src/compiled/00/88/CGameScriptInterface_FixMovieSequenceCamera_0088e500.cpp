// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?FixMovieSequenceCamera@CGameScriptInterface@@UBEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern unsigned char g_movieSeqCameraFixed;

void CGameScriptInterface::FixMovieSequenceCamera(bool fixed) const
{
    g_movieSeqCameraFixed = (unsigned char)(fixed == 0);
}
