// CVectorMap<float,EConversationAttitude>::Insert(const float& key, const EConversationAttitude& value) -- the CSubtitledMessage attitude map: append a {key, attitude} pair to the STLport vector at +0 (in place when there is room, else through _M_insert_overflow) and mark the map dirty (+0xd, re-sorted on the next lookup)
// Grade: RELOCATION_MATCH (near-miss retry agent901) -- a same-TU noinline _M_insert_overflow stand-in (0x004D1250, tag unnamed) restores retail's register choice and drops the frame re-read of the value word (101 -> 95)
// Leaf: ?Insert@?$CVectorMap@MW4EConversationAttitude@@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@@QAEXABMABW4EConversationAttitude@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D1E20, 95 bytes, `ret 8`. No direct callers (an unreferenced COMDAT
//   copy of the instantiation).
// Callee: vector<pair<float,EConversationAttitude>>::_M_insert_overflow(pos, x, const __false_type&, 1, true)
//   0x004D1250 (thiscall, `ret 14h`; malloc/free only = the POD 8-byte element; catalogued as `std::vector_Realloc_And_Copy`).
// Label correction: the catalog's `std_vector_push_back_pair_64bit_v2` is descriptive; Ego_r.pdb names the member
//   `?Insert@?$CVectorMap@MW4EConversationAttitude@@...@@QAEXABMABW4EConversationAttitude@@@Z`. Same family as the landed CVectorMap Add rows
//   (0x006FCF40: vector +0, empty Compare +0xc, Dirty +0xd).
// Shape: `Vector.push_back(value_type(key, value)); Dirty = true;` with STLport push_back inlined: the pair temporary
//   (key and value words) is built in the frame first, the in-place construct sits behind the placement-new null test
//   and bumps finish with a memory `add`, the full case passes a fresh `__false_type()` tag homed in the dead `key`
//   argument slot; the Dirty store is tail-duplicated into both arms. Tried: pair temporary, make_pair, a trivial
//   user ~pair() -- all give the same 101-byte allocation.
// Port: engine/CVectorMap.h on stlport/fable_containers.h, the form of the kit's 0x005E3620; the growth body stays visible and out of line.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CVectorMap.h"
enum EConversationAttitude { ATTITUDE_NONE };
template void CVectorMap<float, EConversationAttitude>::Insert(const float&, const EConversationAttitude&);
