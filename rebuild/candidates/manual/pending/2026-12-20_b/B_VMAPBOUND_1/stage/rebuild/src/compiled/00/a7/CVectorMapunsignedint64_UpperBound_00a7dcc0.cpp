// CVectorMap<unsigned __int64, CANavQuadTreeNode*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >::UpperBound(const K& key)
//   -- binary search over the sorted std::pair<K, V> vector for the first element whose key is greater than key
// Leaf: ?UpperBound@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEPAU?$pair@_KPAVCANavQuadTreeNode@@@std@@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7DCC0, thiscall, `ret 4`, no callees.
// Identity: the non-const CVectorMap::UpperBound of the shared engine/CVectorMap.h (FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND), spelt
//   (std::pair element) as its binder CNavQuadTree::SetSwitchableNodesAsBlocked 0x00A79240 binds it (reloc_bindings) and emits it as a
//   pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to the binder's copies (3 / 3 shared COMDATs).
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template CVectorMap<unsigned __int64, CANavQuadTreeNode*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >::iterator
    CVectorMap<unsigned __int64, CANavQuadTreeNode*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >::UpperBound(const unsigned __int64&);
