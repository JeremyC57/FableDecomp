// Leaf: ??0CCodaListener@@QAE@XZ
// probe (wfn4 F-N2-3): the CCodaListener constructor on engine/CCodaListener.h as it stands (PASS22 declaration); CCodaObject declares no
// constructor, so its implicit one is expanded inline instead of the retail call to 0x00C4CF20.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaListener.h"
CCodaListener::CCodaListener()
    : m_ffUpdate(0x80000000)
{
}
