// CAmbientSource::ClearTriggers() -- Remove each ambient record, release its live handle, and delete it.
// Leaf: ?ClearTriggers@CAmbientSource@@QAEXXZ
// Identity: own destructor caller00c4741f, real PKCTRList virtual Head11/Remove8, item release00c62500 and destructor00c62340. Descriptive ambient emitter/source identities.
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?ClearTriggers@SContext_00c62500@@QAEXXZ; the class is the ambient source, as in the landed CreateTriggers 0x00C47050 and CreateChannels 0x00C470E0.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CAmbientSource.h"

void CAmbientSource::ClearTriggers()
{
    while (CAmbientTrigger* item = m_triggers.GetFirst()) {
        m_triggers.Remove(item);
        item->RemoveHandle(this);
        delete item;
    }
}
