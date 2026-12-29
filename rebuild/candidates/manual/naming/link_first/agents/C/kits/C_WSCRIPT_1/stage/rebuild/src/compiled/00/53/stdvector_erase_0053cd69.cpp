// std::vector::erase(iterator first, iterator last) -- (vector<std::map<unsigned long, NUISystem::CUIState> >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy the vacated tail through the out-of-line __destroy_aux, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@V?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@2@@std@@QAEPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@PAV32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053CD69, 55 bytes (size-optimised TU, frame pointer, odd entry), thiscall, `ret 8`, returns first.
// Identity: std::vector<std::map<unsigned long, NUISystem::CUIState> >::erase(iterator, iterator) -- proven; evidence: its callers are the landed NUISystem::CList::DoRecomputeOffsets 0x0053C332, which erases [begin, end) of the vector at +0x17C, and the clear() 0x0053CEEB; +0x17C is CList::ScrollingChildrenStates (Ego_r.pdb +0x1B4, vector<map<unsigned long, NUISystem::CUIState> >; the landed push_back 0x0053CFC2 and SetDefaultChild 0x005362AD agree, and PositionOffset +0x188 is written just before); the 12-byte element's operator= 0x0042CE7A is the _Rb_tree assignment (self test, clear 0x0042ABE1, node count 0, empty-root header relink) and its destructor 0x0042B755 clears and frees the header node; the PDB name sets hold vector<map<unsigned long, NUISystem::CUIState> >::erase
//   Family G072 (seven byte-identical bodies, one COMDAT per T: retail has no ICF). Catalogue label "CArray_BodyPartMesh::ReplaceRange" is propagated/behavioural.
// Callees: std::__copy<T*, T*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x0053CC38 (`__fastcall`: first in
//   ecx, last in edx, result / tag reference / null distance pointer on the stack, `ret 0Ch`; 0xC-byte elements, the element's
//   operator= 0x0042CE7A); std::__destroy_aux<T*>(first, last, const __false_type&) 0x0053CC6A (`__fastcall`, `ret 4`; the map's ~_Rb_tree 0x0042B755 on each element).
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` -- stlport/fable_containers.h, instantiated here: both callees are `__fastcall`
//   functions whose bodies this file sees and that never touch their tag, so VC7.1 homes both tags in the live `first` slot ([ebp+0Bh]) as retail does.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
typedef std::map<unsigned long, NUISystem::CUIState> _Elem;
template _Elem* std::vector<_Elem>::erase(_Elem*, _Elem*);
