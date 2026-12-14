// Leaf: ?DeleteChangesList@CEAXListener@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

void CEAXListener::DeleteChangesList()
{
    while (lpChanges) {
        _CHANGES* change = lpChanges;
        lpChanges = change->next;
        CodaFree(change);
    }
}
