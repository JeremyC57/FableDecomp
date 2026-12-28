// CVectorMap::Insert(const unsigned __int64& key, const std::list<C2DLineF>& value) -- append a (key, line list) entry to the navigation layer's switchable line-list map (an unsorted pair vector) and mark it dirty
// Leaf: ?Insert@?$CVectorMap@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@@QAEXAB_KABV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A852B0, 141 bytes (+ int3 padding), thiscall `ret 8`.
// Identity: Ego_r struct_layouts CNavigationLayer::SwitchableLineLists = CVectorMap<unsigned __int64, list<C2DLineF> > (+32);
//   CVectorMap<K, V, C> = STLport vector<pair<K, V> > (12 bytes) + empty Compare +0x0C + bool Dirty +0x0D (GOTCHAS, 0x00A34950).
//   The catalog label "Vector_PushBack_ControlTreeNode_With_Sort" is descriptive (no tree node, no sort: Insert only appends and
//   sets Dirty; Sort() happens later). Ego_r.pdb is a Dinkumware build, so the STLport spellings follow the landed TU siblings.
// Callees: malloc 0x00BFEA0E (the temporary's 0x18-byte list sentinel), list<C2DLineF>::_M_insert_dispatch 0x005152C0 (landed:
//   `??$_M_insert_dispatch@U?$_List_iterator@VC2DLineF@@U?$_Const_traits@...`), the pair copy constructor 0x00A825D0 (landed
//   `??0?$pair@...`), vector<pair<...> >::_M_insert_overflow 0x00A84C20 (landed `?_M_insert_overflow@`), _List_base<C2DLineF>::~_List_base
//   0x005127A0 (landed `??1?$_List_base@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAE@XZ`, list's `~list() {}` inline).
// Shape (chunk 859): the stock STLport 4.6 text (`push_back(value_type(key, value)); Dirty = true;`, the pair ctor, the list copy
//   constructor `insert(begin(), x.begin(), x.end())`, the _List_base ctor / dtor, the proxy's `_M_data(p)` init) with the BODIES
//   of every out-of-line callee that receives the temporary's address defined in this TU, as retail's TU had them
//   (_M_insert_dispatch 0x005152C0, the pair copy constructor 0x00A825D0, _M_insert_overflow 0x00A84C20 and its
//   __uninitialized_copy / __uninitialized_fill_n / __destroy_aux helpers, ~_List_base 0x005127A0). With the bodies visible VC7.1
//   treats the temporary as unaliased: the dead proxy zero store goes, the fresh sentinel's begin() folds to the sentinel,
//   x.begin() / x.end() are loaded before the sentinel store (landed sibling 0x00A84500 lesson: with the callees only
//   declared, VC7.1 treats the escaped temporary as aliased and keeps the store / reloads).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned __int64, std::list<C2DLineF> >::Insert(const unsigned __int64&, const std::list<C2DLineF>&);
