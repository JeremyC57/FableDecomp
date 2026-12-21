// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<unsigned long, long, CKeyPairCompareLess<unsigned long, long> >) append the (key, value) pair to the unsorted vector map and mark it dirty
// Leaf: ?Insert@?$CVectorMap@KJV?$CKeyPairCompareLess@KJ@@@@QAEXABKABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B7A50, 94 bytes (+ int3 padding to 96), thiscall `ret 8`.
// Identity (proven): CVectorMap<unsigned long, long, CKeyPairCompareLess<unsigned long, long> >::Insert; evidence: its grow callee 0x009B61F0 is the landed vector<pair<unsigned long, long> >::_M_insert_overflow, which CDefinitionManager::LoadBinaryDefinitions 0x009AFB90 calls from an inlined Insert (Dirty at +0x0D) -- Ego_r.pdb's CDefinitionManager::NameCRCToIndexMap, CVectorMap<unsigned long, long, CKeyPairCompareLess<unsigned long, long> >; FableWin.pdb names this Insert
// Label: the manifest's "StdVector_PushBack_8byte" is propagated/behavioural (family H069: six Insert bodies over 8-byte pairs of two 4-byte
//   halves; retail has no identical-code folding, so each address is one instantiation). No call, jump or data reference reaches
//   this COMDAT: its users inline it.
// Callee: vector<pair<K, V> >::_M_insert_overflow(pos, x, tag, fill_len, atend) @ 0x009B61F0 (landed: vector<pair<unsigned long, long> >::_M_insert_overflow).
// Layout: CVectorMap = STLport vector<pair<K, V> > (12 bytes) + empty Compare +0x0C + Dirty +0x0D: the shared engine/CVectorMap.h
//   (FABLE_RETAIL_CVECTORMAP_INSERT + INSERT_KEYVALUE + INSERT_VALUE_TYPE, the opt-ins of the landed inlined caller 0x009AFB90) on
//   stlport/fable_containers.h; explicit instantiation of the member.
// Shape: `push_back(pair<K, V>(key, value)); Dirty = true;` -- the pair temporary in an 8-byte frame (key in ecx, value in edx),
//   STLport push_back's placement copy from the registers behind the null test and `++_M_finish`, or _M_insert_overflow with the
//   empty tag homed in the dead `key` slot; Dirty set on both exits. The header's real _M_insert_overflow body (reads x, no
//   escape) gives the register forwarding.

#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, long, CKeyPairCompareLess<unsigned long, long> >::Insert(const unsigned long& key, const long& value);
