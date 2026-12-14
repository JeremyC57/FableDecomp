// Flags: /O2 /Oy /W3
// Descriptive: shared CSoundEvent::CheckState from the existing caller binding and the state dispatch.
// Inferred: release assertions erase the predicates. Observed calls pass the expected state or -1.
// CSoundEvent::CheckState checks a caller-supplied state. Callers pass -1 to accept any state.
// The release switch and its seven arms are visible in retail. The exact diagnostic predicate is inferred.
// Leaf: ?CheckState@CSoundEvent@@QAEXJ@Z
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "libpk/CSoundEventGroup.h"
#include "fable_assert.h"

void CSoundEvent::CheckState(long expected)
{
    switch (State) {
    case 0:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 0);
        break;
    case 1:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 1);
        break;
    case 2:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 2);
        break;
    case 3:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 3);
        break;
    case 4:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 4);
        break;
    case 5:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 5);
        break;
    case 6:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 6);
        break;
    }
}
