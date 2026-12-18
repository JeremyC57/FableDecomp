// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?GetNextInOpinionAttitudeGraph@CGameScriptInterface@@UBE?AW4EOpinionAttitudeType@@W42@@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern int g_OpinionAttitudeGraph[];

EOpinionAttitudeType CGameScriptInterface::GetNextInOpinionAttitudeGraph(EOpinionAttitudeType attitude) const
{
    return (EOpinionAttitudeType)g_OpinionAttitudeGraph[attitude];
}
