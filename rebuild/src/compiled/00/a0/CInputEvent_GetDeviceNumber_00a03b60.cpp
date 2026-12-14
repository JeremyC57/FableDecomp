//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a03b60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetDeviceNumber@CInputEvent@@QBEJXZ
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#include "engine/CInputEvent.h"

long CInputEvent::GetDeviceNumber() const
{
    return DeviceNumber;
}
