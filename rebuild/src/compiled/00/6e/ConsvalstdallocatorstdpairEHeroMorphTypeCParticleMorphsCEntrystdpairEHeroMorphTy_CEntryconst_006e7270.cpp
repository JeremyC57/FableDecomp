// Forwarder to a member of the sub-object pointer at this+0xc. VC7.1 tail-calls
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
//
// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?EndFadeScreen@CGameScriptInterface@@IAEXXZ
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDCUTFADE_CALLEES
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_ENDSCREENFADEOUT
#include "engine/CGameScriptInterface.h"
#include "engine/CDisplayEngine.h"

void CGameScriptInterface::EndFadeScreen()
{
    DisplayEngine->EndScreenFadeOut();
}
