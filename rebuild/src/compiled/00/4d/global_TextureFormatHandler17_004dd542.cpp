// std::_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, CAIStateGroupBase*>, ...>::_Rb_tree(const less&, const allocator_type&) --
//   STLport 4.6 tree constructor: _Rb_tree_base(alloc) allocates the header, then count 0, header red, parentless, self-linked
// Leaf: ??0?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@@std@@QAE@ABU?$less@W4EIdleStateGroup@@@1@ABV?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD542, 42 bytes, thiscall `ret 8`, /Os.
// Identity: the only caller is map<EIdleStateGroup,CAIStateGroupBase*>::map() 0x004DFAA7 (respelt in this run). Was the made-up self
//   TextureFormat_Handler_17; it called the base constructor 0x004DBC63 as the made-up ?ListNode_AllocateNode_004dd542@@YGXK@Z.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`; a plain std:: spelling (agree_std, Q57-2).
// Model: the landed 0x00593A9D form (FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE, explicit instantiation; the base constructor 0x004DBC63 is
//   a call).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;
template std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, CAIStateGroupBase*>, std::_Select1st<std::pair<const EIdleStateGroup, CAIStateGroupBase*> >,
    std::less<EIdleStateGroup>, std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> > >::_Rb_tree(const std::less<EIdleStateGroup>&,
    const std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> >&);
