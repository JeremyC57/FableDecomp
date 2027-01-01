// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >) append the (key, value) pair to the unsorted vector map and mark it dirty
// Leaf: ?Insert@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEXABW4ETCInterfaceType@@ABQAVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CD400, 94 bytes (+ int3 padding to 96), thiscall `ret 8`.
// Identity (proven): CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::Insert; evidence: its grow callee 0x004CCCE0 is otherwise called by CThing::AddTC 0x004C9D60, which inlines this Insert (pair push, Dirty at +0x0D) on the vector map at this+0x44 -- Ego_r.pdb's CThing::Components (+0x48 there), CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >, CThing's only vector map -- and by 0x004CD2F0; FableWin.pdb names this Insert
// Label: the manifest's "std_vector_push_back_pair_64bit" is propagated/behavioural (family H069: six Insert bodies over 8-byte pairs of two 4-byte
//   halves; retail has no identical-code folding, so each address is one instantiation). No call, jump or data reference reaches
//   this COMDAT: its users inline it.
// Callee: vector<pair<K, V> >::_M_insert_overflow(pos, x, tag, fill_len, atend) @ 0x004CCCE0 (landed: std_vectorReallocAndCopy_004ccce0, element descriptive there).
// Layout: CVectorMap = STLport vector<pair<K, V> > (12 bytes) + empty Compare +0x0C + Dirty +0x0D (as the landed
//   CVectorMap<unsigned __int64, bool>::Insert 0x00A83770): engine/CVectorMap.h and stlport/fable_containers.h.
// Shape: `push_back(pair<K, V>(key, value)); Dirty = true;` -- the pair temporary in an 8-byte frame (key in ecx, value in edx),
//   STLport push_back's placement copy from the registers behind the null test and `++_M_finish`, or _M_insert_overflow with the
//   empty tag homed in the dead `key` slot; Dirty set on both exits. The register forwarding needs the visible body of
//   _M_insert_overflow (stlport/fable_containers.h; reads x, no escape); declared only, VC7.1 re-reads the temporary from the frame.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CTCBase;

template void CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase* > >::Insert(const ETCInterfaceType& key, CTCBase* const& value);