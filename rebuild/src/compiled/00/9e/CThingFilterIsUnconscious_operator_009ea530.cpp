//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009ea530 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z
#define FABLE_RETAIL_FRONTEND_INPUT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CConsole.h"

bool CConsole::ProcessInput(const CInputEvent&)
{
    return false;
}
