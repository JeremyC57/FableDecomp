// std::_Rb_tree of map<CCharString, CArray<unsigned long> >::_M_lower_bound(const key_type&) const -- STLport 4.6 _tree.c
// Leaf: ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D2BA0, thiscall `ret 4`; returns the node pointer.
// Identity: map<CCharString, CArray<unsigned long> >: its operator[] 0x009D4810 (landed) binds this name.
// Model: explicit instantiation of the shared stlport/fable_map.h member (form of landed 0x006BCEC0).
// Pick-any: the file also emits a 39-byte copy of ??MCCharString@@QBE_NABV0@@Z, the inline operator< of fable_string.h, expanded at every use here. Unreached; identical to the copy in 0x0042D131 at HEAD. One old line of reloc_bindings.tsv (caller 0x009E5120) has the name at 0x009E6530, which is CCharString::FastCompare.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS       // with the next one: less<CCharString>::operator() comes out as its home 0x0042AAB3
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
template std::_Rb_tree_node<std::pair<CCharString const, CArray<unsigned long> > >* std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<unsigned long> >, std::_Select1st<std::pair<CCharString const, CArray<unsigned long> > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CArray<unsigned long> > > >::_M_lower_bound(CCharString const&) const;
