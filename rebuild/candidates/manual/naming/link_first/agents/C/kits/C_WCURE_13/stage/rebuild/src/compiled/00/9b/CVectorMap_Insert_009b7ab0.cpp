// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long> >) append the (key, value) pair to the unsorted vector map and mark it dirty
// Leaf: ?Insert@?$CVectorMap@KKV?$CKeyPairCompareLess@KK@@@@QAEXABK0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B7AB0, 94 bytes (+ int3 padding to 96), thiscall `ret 8`.
// Identity (proven): CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long> >::Insert; evidence: its grow callee 0x009B6300 is the landed vector<pair<unsigned long, unsigned long> >::_M_insert_overflow, which CDefinitionManager::SaveBinaryDefinitions 0x009AF7A0 calls from an inlined Insert (Dirty at +0x0D) -- Ego_r.pdb's CDefinitionManager::CompressedOffsets, CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long> >; FableWin.pdb names this Insert
// Label: the manifest's "StdVector_PushBack_8byte_v2" is propagated/behavioural (family H069: six Insert bodies over 8-byte pairs of two 4-byte
//   halves; retail has no identical-code folding, so each address is one instantiation). No call, jump or data reference reaches
//   this COMDAT: its users inline it.
// Callee: vector<pair<K, V> >::_M_insert_overflow(pos, x, tag, fill_len, atend) @ 0x009B6300 (landed: vector<pair<unsigned long, unsigned long> >::_M_insert_overflow).
// Layout: CVectorMap = STLport vector<pair<K, V> > (12 bytes) + empty Compare +0x0C + Dirty +0x0D (engine/CVectorMap.h).
// Shape: `push_back(pair<K, V>(key, value)); Dirty = true;` -- the pair temporary in an 8-byte frame (key in ecx, value in edx),
//   STLport push_back's placement copy from the registers behind the null test and `++_M_finish`, or _M_insert_overflow with the
//   empty tag homed in the dead `key` slot; Dirty set on both exits. The register forwarding needs the body of
//   _M_insert_overflow in sight (reads x, no escape; declared only, VC7.1 re-reads the temporary from the frame): the shared
//   stlport/fable_containers.h body, whose copy here equals 0x009B6300.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, unsigned long>::Insert(const unsigned long&, const unsigned long&);
