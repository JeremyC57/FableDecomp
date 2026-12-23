// `dynamic initializer for 'NSpeechGainManager::LayerCount'' (0x013BAB94): the constructor folds to static zero data, then registers the
//   destructor thunk 0x012294F0 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E3E0, 12 bytes
// Name of the static: Ego_d exact; Ego_r dynamic initializer, first of three in this order.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x012294F0. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NSpeechGainManager.h"

std::vector<unsigned short> NSpeechGainManager::LayerCount;   // 0x013BAB94
