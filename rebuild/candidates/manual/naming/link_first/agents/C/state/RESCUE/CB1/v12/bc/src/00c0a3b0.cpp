// Leaf: ?ForEach@?$PKCTRList@VCStreamSoundBank@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0A3B0. Slot 10 at 012b1c00 and 012b1c98 wraps the typed visitor and passes it to implementation slot 13. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CStreamSoundBank to its owner at +4 through slot 9.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CStreamSoundBank;

template<> void PKCTRList<CStreamSoundBank>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CStreamSoundBank> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
