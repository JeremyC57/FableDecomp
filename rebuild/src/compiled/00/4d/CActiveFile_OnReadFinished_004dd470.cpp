// std::_Rb_tree<CDefString, pair<CDefString const, long>, _Select1st<..>, CCompareDefString<long> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@VCDefString@@U?$pair@$$CBVCDefString@@J@std@@U?$_Select1st@U?$pair@$$CBVCDefString@@J@std@@@3@V?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD470, 23 bytes, compiled for size.
// Identity: the tree of CFireEffectCreationSet::ContainmentMap (Ego_r.pdb map<CDefString, long, CCompareDefString<long> >). Called by ~CFireEffectCreationSet 0x004E0A1F and
//   CPersistContext::Transfer<CFireEffectCreationSet> 0x004E59E1; 0x004DF98D is the 5-byte ~map that jumps here; it calls this tree's clear() 0x004DBB20. Was the free function OnReadFinished_11.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
template std::_Rb_tree<CDefString, std::pair<CDefString const, long>, std::_Select1st<std::pair<CDefString const, long> >, CCompareDefString<long>, std::allocator<std::pair<CDefString const, long> > >::~_Rb_tree();
