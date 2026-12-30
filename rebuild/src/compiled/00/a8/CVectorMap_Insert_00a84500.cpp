// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<long, CCountedPointer<CNavConnectorNode>, CKeyPairCompareLess<...> >) append a {key, counted pointer} entry to the map's vector (unsorted) and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@JV?$CCountedPointer@VCNavConnectorNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@@QAEXABJABV?$CCountedPointer@VCNavConnectorNode@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84500, 133 bytes, thiscall `ret 8`; no direct callers (an emitted COMDAT).
// Identity (proven): CVectorMap<long, CCountedPointer<CNavConnectorNode>, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode> > >::Insert(const long&, const CCountedPointer<CNavConnectorNode>&); evidence: its _M_insert_overflow 0x00A838F0 is also called at 0x00A7954E / 0x00A797FE by the two ConnectVerticalMapEdge-labelled bodies 0x00A793D0 / 0x00A79680, which `new` an 8-byte CNavConnectorNode (Ego_r.pdb size 8; landed constructor 0x00A78A90), wrap it in a counted block {1, DeleteFunc 0x00A82FA0, node}, append it to this+0x78 and set Dirty -- the ConnectorNodes map CNavQuadTree::LinkToNeighbouringMaps sorts through 0x00A84CF0 (H047); Ego_r.pdb / FableWin.pdb name ?Insert@?$CVectorMap@ for exactly the six H047 pair types (plus CCharString / CEntityScriptBindingBase and unsigned __int64 / CActiveEntityScriptBase, other shapes).
// Label: the manifest's "Vector_PushBack_CountedPointer" is propagated (family H051: six byte-identical bodies, each its own COMDAT; retail has
//   no identical-code folding, so each address is one map type).
// Callees: std::vector<pair<long, CCountedPointer<CNavConnectorNode> > >::_M_insert_overflow 0x00A838F0 and operator delete
//   0x00BFE9BC (the temporary's counted pointer released).
// Shape: landed CVectorMap<long, CSoundBankRecord>::Insert 0x009937D0 model: `Data.push_back(value_type(key, value));
//   Dirty = true;` -- the pair temporary in the frame (`inc [Info]`), push_back inlined (placement copy under its null
//   test; overflow with the __false_type tag homed on the dead key slot), the temporary destroyed and Dirty (+0xD) set.
//   Retail keeps key / Data / Info in ecx / edx / esi across the `inc [Info]` although the temporary's address goes to
//   _M_insert_overflow: that needs the overflow's STLport body (and the uninitialized-copy / fill / destroy helpers it
//   calls) defined in this TU, as retail emits them here (0x00A838F0); with the overflow only declared VC7.1 treats the
//   escaped temporary as aliased and reloads it after every reference-count write (166 v 133).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CNavConnectorNode;
template void CVectorMap<long, CCountedPointer<CNavConnectorNode> >::Insert(const long&, const CCountedPointer<CNavConnectorNode>&);
