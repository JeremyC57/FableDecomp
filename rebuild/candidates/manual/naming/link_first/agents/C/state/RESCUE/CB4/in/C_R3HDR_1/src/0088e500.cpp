// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?FixMovieSequenceCamera@CGameScriptInterface@@UBEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::FixMovieSequenceCamera(bool fixed) const
{
    NTCScriptedControl::CActionTalkBase::SetGlobalUseCameraTags(!fixed);
}
