// CInstance::Stop() -- takes the reply out of the stop mailbox at +0xD8.
// Leaf: ?Stop@CInstance@@QAEXXZ
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?CComponent_GetCurrentState@@YIPAUCUIState@@PAUCComponent@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38AF0.
#include "libpk/CInstance.h"

void CInstance::Stop()
{
    int message;
    m_cc.m_entry.Receive(&message);
}
