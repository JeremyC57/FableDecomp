// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> >) append the (key, value) pair to the unsorted vector map and mark it dirty
// Leaf: ?Insert@?$CVectorMap@W4EReactionSpeechType@@JV?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@@QAEXABW4EReactionSpeechType@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006811C0, 94 bytes (+ int3 padding to 96), thiscall `ret 8`.
// Identity (proven): CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> >::Insert; evidence: its grow callee 0x00680E60 is the landed vector<pair<EReactionSpeechType, long> >::_M_insert_overflow, which the landed CSimVoice::Add 0x00680A40 calls from its inlined Insert on CSimVoice::Voices (Ego_r.pdb CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> >); FableWin.pdb names this Insert
// Label: the manifest's "std::vector::push_back_pair" is propagated/behavioural (family H069: six Insert bodies over 8-byte pairs of two 4-byte
//   halves; retail has no identical-code folding, so each address is one instantiation). No call, jump or data reference reaches
//   this COMDAT: its users inline it.
// Callee: vector<pair<K, V> >::_M_insert_overflow(pos, x, tag, fill_len, atend) @ 0x00680E60 (landed: vector<pair<EReactionSpeechType, long> >::_M_insert_overflow).
// Layout: CVectorMap = STLport vector<pair<K, V> > (12 bytes) + empty Compare +0x0C + Dirty +0x0D (as the landed
//   CVectorMap<unsigned __int64, bool>::Insert 0x00A83770); local classes, Review at landing.
// Shape: `push_back(pair<K, V>(key, value)); Dirty = true;` -- the pair temporary in an 8-byte frame (key in ecx, value in edx),
//   STLport push_back's placement copy from the registers behind the null test and `++_M_finish`, or _M_insert_overflow with the
//   empty tag homed in the dead `key` slot; Dirty set on both exits. The register forwarding needs the same-TU stand-in body of
//   _M_insert_overflow (reads x, no escape); declared only, VC7.1 re-reads the temporary from the frame.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // growth 0x00680E60 stays a call, body visible
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"
template void CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> >::Insert(const EReactionSpeechType& key, const long& value);
