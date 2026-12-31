// Leaf: ?Visit@CSoundResourceUpdateVisitor@@UAEXPAUCSoundResource@@@Z
// 0x00C2A460. Slot 0 at 012b4170 is followed by the deleting destructor. Immediately after the 012b4168 reset, the same +0x38 list receives this visitor at 00c2a750. It calls 00c37840 to start, stop or adjust the loop voice from the resource volume at +0xc.
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CAmbientSoundList.h"                // CSoundResource
#include "libpk/CResourceVisitors.h"

void CSoundResourceUpdateVisitor::Visit(CSoundResource* resource)
{
    resource->Update();
}
