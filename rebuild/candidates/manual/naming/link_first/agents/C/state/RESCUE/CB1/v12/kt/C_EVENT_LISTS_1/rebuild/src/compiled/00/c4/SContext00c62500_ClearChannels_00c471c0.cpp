// CAmbientSource::ClearChannels() -- Remove each ambient record, release its live handle, and delete it.
// Leaf: ?ClearChannels@CAmbientSource@@QAEXXZ
// Identity: own destructor caller00c47418, real PKCTRList virtual Head11/Remove8, item release00c62180 and destructor00c62140. Descriptive ambient emitter/source identities.
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?ClearChannels@SContext_00c62500@@QAEXXZ; the class is the ambient source, as in the landed CreateTriggers 0x00C47050 and CreateChannels 0x00C470E0.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CAmbientSource.h"

void CAmbientSource::ClearChannels()
{
    while (CAmbientChannel* item = m_channels.GetFirst()) {
        m_channels.Remove(item);
        item->ReleaseHandle(this);
        delete item;
    }
}
