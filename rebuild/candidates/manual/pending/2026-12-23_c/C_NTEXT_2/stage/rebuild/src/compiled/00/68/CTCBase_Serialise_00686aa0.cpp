// CTCBase::Serialise(CPersistContext& context, bool saving) -- a save leaves out a component that is not serialisable; everything else goes to the virtual OnSerialise
// Leaf: ?Serialise@CTCBase@@QAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00686AA0, 50 bytes. Callers: the persist code of the thing, 0x004C8782 and 0x004CA86E.
// Callees: virtual slot 23 IsComponentSerialisable (CTCBase's own is 0x00686970) and slot 1 OnSerialise (0x00686960).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#include "engine/CTCBase.h"
#include "engine/CPersistContext.h"
void CTCBase::Serialise(CPersistContext& context, bool saving)
{
    if (context.IsSaving() && !IsComponentSerialisable())
        return;
    OnSerialise(context, saving);
}
