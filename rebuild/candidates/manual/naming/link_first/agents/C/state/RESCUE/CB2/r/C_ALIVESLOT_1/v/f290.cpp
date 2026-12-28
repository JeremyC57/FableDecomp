// CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing& thing) -- a filter for the messages aimed at a thing: it keeps the thing's 64-bit id
// Leaf: ??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF290, length 18 bytes. No callees.
// Shape: the two halves of CThing's id at +0x18 are copied to UID at +0x00; `ret 4`. The name is that of both PDBs (FableWin.pdb: message_event_filters.cpp, line 63).
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29
#include "fable_string.h"
#include "engine/EMessageEventType.h"
#include "engine/CThing.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"

CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing& thing) : UID(thing.GetUniqueID())
{
}
