// std::map<EClothingSuitPart, bool>::insert(iterator position, const value_type& x) -- hinted insert: forward to the tree's insert_unique(position, x) and return its iterator
// Leaf: ?insert@?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBB7D, 29 bytes, thiscall `ret 0Ch` (hidden result, position, x): `push x ;
//   mov edx,position ; push ecx ; mov eax,esp ; push result ; mov [eax],edx ; call 0x005BB85A ; mov eax,result` -- the
//   iterator's user copy constructor copies position into the reserved slot; `this` (the tree _M_t at +0) stays in ecx.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 455 "the 'TransferIn'/'FindInsertPos' rows are insert(hint, v)"; hand455
//   README callee notes): the only caller is the landed std::map<EClothingSuitPart, bool>::operator[] 0x005BBC4E (call at 0x005BBC83),
//   whose `i = insert(i, value_type(k, T()))` binds this Leaf -> 005bbb7d in reloc_bindings; the body is STLport 4.6 _map.h
//   `insert(iterator, const value_type&) { return _M_t.insert_unique(position, x); }` with insert_unique(iterator, const
//   value_type&) at 0x005BB85A.
// Shape: the shared STLport 4.6 body (stlport/fable_map.h), explicitly instantiated on the real types; size TU.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
#pragma optimize("s", on)
typedef std::map<EClothingSuitPart, bool> TPartMap;
template TPartMap::iterator TPartMap::insert(TPartMap::iterator, const TPartMap::value_type&);
