// CInstance::Start() -- asks the decoder thread to exit and waits in state 5 (the manager calls it for an idle instance).
// Leaf: ?Start@CInstance@@QAEXXZ
// Naming (R1, 2026-12-24): the self was ?CTCActivationReceptorBase_AddTrigger@@YIXPAVCTCActivationReceptorBase@@PAVCTCActivationTrigger@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38A20.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

void CInstance::Start()
{
    m_registry.RequestExit(reinterpret_cast<CDecoderExitReplyMailbox*>(&m_entry));
    m_state = 5;
}
