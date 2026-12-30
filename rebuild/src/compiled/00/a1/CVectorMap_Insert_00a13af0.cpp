// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<long, CCountedPointer<CContainmentVolume>, CKeyPairCompareLess<...> >) append a {key, counted pointer} entry to the map's vector (unsorted) and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@JV?$CCountedPointer@VCContainmentVolume@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@@QAEXABJABV?$CCountedPointer@VCContainmentVolume@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A13AF0, 133 bytes, thiscall `ret 8`; no direct callers (an emitted COMDAT).
// Identity (proven): CVectorMap<long, CCountedPointer<CContainmentVolume>, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> > >::Insert(const long&, const CCountedPointer<CContainmentVolume>&); evidence: its _M_insert_overflow 0x00A139B0 is also called at 0x00A1323A by 0x00A12EE0 (called from the CPhysicsMeshObject code at 0x00821974), which appends to its CVectorMap& argument ([esp+78h]: push_back, Dirty +0xD) and then sorts that same map through the CContainmentVolume introsort_loop 0x008274B0 (0x00A13307; H047 proves its element) and insertion sort 0x008270E0; this TU (0x00A13xxx) keeps its own Insert COMDAT; Ego_r.pdb / FableWin.pdb name ?Insert@?$CVectorMap@ for exactly the six H047 pair types (plus CCharString / CEntityScriptBindingBase and unsigned __int64 / CActiveEntityScriptBase, other shapes).
// Label: the manifest's "Vector_PushRefcountedItem" is propagated (family H051: six byte-identical bodies, each its own COMDAT; retail has
//   no identical-code folding, so each address is one map type).
// Callees: std::vector<pair<long, CCountedPointer<CContainmentVolume> > >::_M_insert_overflow 0x00A139B0 and operator delete
//   0x00BFE9BC (the temporary's counted pointer released).
// Shape: landed CVectorMap<long, CSoundBankRecord>::Insert 0x009937D0 model: `Data.push_back(value_type(key, value));
//   Dirty = true;` -- the pair temporary in the frame (`inc [Info]`), push_back inlined (placement copy under its null
//   test; overflow with the __false_type tag homed on the dead key slot), the temporary destroyed and Dirty (+0xD) set.
//   Retail keeps key / Data / Info in ecx / edx / esi across the `inc [Info]` although the temporary's address goes to
//   _M_insert_overflow: that needs the overflow's STLport body (and the uninitialized-copy / fill / destroy helpers it
//   calls) defined in this TU, as retail emits them here (0x00A139B0); with the overflow only declared VC7.1 treats the
//   escaped temporary as aliased and reloads it after every reference-count write (166 v 133).
// Flags: /Gr
#include "rebuild_abi.h"
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CContainmentVolume;

template void CVectorMap<long, CCountedPointer<CContainmentVolume> >::Insert(const long&, const CCountedPointer<CContainmentVolume>&);
