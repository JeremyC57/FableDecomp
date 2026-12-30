// CVectorMap<float,CCharString>::Insert(const float& key, const CCharString& value) -- the CSubtitledMessage text map: append a {key, text} pair to the STLport vector at +0 (in place when there is room, else through _M_insert_overflow), destroy the pair temporary and mark the map dirty (+0xd, re-sorted on the next lookup)
// Leaf: ?Insert@?$CVectorMap@MVCCharString@@V?$CKeyPairCompareLess@MVCCharString@@@@@@QAEXABMABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D2060, 130 bytes, `ret 8`. No direct callers (an unreferenced COMDAT
//   copy of the instantiation).
// Callees: CCharString copy constructor 0x0099EC30, ~CCharString 0x0099EAE0,
//   vector<pair<float,CCharString>>::_M_insert_overflow(pos, x, const __false_type&, 1, true) 0x004D1940 (thiscall,
//   `ret 14h`; catalogued as the descriptive `Vector_Reserve_And_Assign`).
// Label correction: the catalog's `std_vector_push_back_EHeroMorphType_CParticleMorphs_CEntry` is propagated; Ego_r.pdb
//   names the member `?Insert@?$CVectorMap@M...@@QAEXABM...@Z` (the EConversationAttitude twin) and the element is the
//   8-byte pair<float, CCharString> of CVectorMap<float,CCharString,CKeyPairCompareLess<float,CCharString>> (key dword +
//   CCharString copy, as in the same-TU __uninitialized_copy 0x004CF9D0). Same family as the landed CVectorMap Add rows
//   (0x006FCF40: vector +0, empty Compare +0xc, Dirty +0xd).
// Shape: `Vector.push_back(value_type(key, value)); Dirty = true;` with STLport push_back inlined: the pair temporary
//   (key dword, CCharString copy) is built first, the room test re-reads finish after the copy constructor, the in-place
//   construct sits behind the placement-new null test, the full case passes a fresh `__false_type()` tag homed in the
//   dead `key` argument slot; the temporary's ~CCharString and the Dirty store are tail-duplicated into both arms.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_string.h"
#include "engine/CVectorMap.h"
template void CVectorMap<float, CCharString>::Insert(const float&, const CCharString&);
