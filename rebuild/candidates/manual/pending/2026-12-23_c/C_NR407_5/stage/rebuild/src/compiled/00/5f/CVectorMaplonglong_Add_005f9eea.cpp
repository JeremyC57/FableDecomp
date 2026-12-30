// CVectorMap<long,long>::Insert(const long& key, const long& value) -- append a {key, value} pair to the map's vector and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@JJV?$CKeyPairCompareLess@JJ@@@@QAEXABJ0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9EEA, 42 bytes, thiscall, `ret 8`; ebp frame of a size TU.
// Callee: vector<pair<long, long> >::push_back(const pair&) @ 0x005947B6.
// Identity: FableWin.pdb ?Insert@?$CVectorMap@JJV?$CKeyPairCompareLess@JJ@@@@QAEXABJ0@Z (0x01ED4C74), the member with this body
//   (push_back of the pair, then Dirty = true). Key and value are 4-byte words in the body and no call or pointer to this copy exists in
//   Fable.exe, so which 4-byte types they are is not proved by the bytes: <long, long> is the instance of the neighbours
//   0x005F7FDF (LowerBound) and 0x005FA496 (Sort), used by CTCInventoryAbilities::SetExpressionToButton 0x005F66D9.
//   The former label CPersistTraits<long>::TransferOut is wrong.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

template void CVectorMap<long, long, CKeyPairCompareLess<long, long> >::Insert(const long&, const long&);
