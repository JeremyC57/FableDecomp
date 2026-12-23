// `dynamic initializer for 'CTCAvoidRegionExit::EntranceMarkers'' (0x013BAEFC): the list constructor allocates and self-links the sentinel node, then registers the
//   destructor thunk 0x01229E60 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F410, 31 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer / atexit destructor.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x01229E60. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCAvoidRegionExit.h"

std::list<CIntelligentPointer<CThing> > CTCAvoidRegionExit::EntranceMarkers;   // 0x013BAEFC
