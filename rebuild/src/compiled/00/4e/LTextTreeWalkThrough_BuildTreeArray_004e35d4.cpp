// std::_Rb_tree<long, pair<long const, CEnginePrimitiveHandle> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E35D4, 53 bytes, compiled for size.
// Identity (best evidence, one source): the clear() 0x004E4108 calls it; it destroys the value with the landed ~pair 0x004DD728.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@CTextTreeWalkThrough@@QAEXPAVTreeNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s",on)
#include "stlport/fable_map.h"
namespace std {
// The value type, with its destructor declared only: retail calls ~pair 0x004DD728 out of line. The shared pair has the implicit destructor, whose copy here
// would expand ~CEnginePrimitiveHandle and with it emit a copy of 0x0041C4A0 (a strong definition in its own row).
template<> struct pair<const long, CEnginePrimitiveHandle> {
    typedef long const first_type;
    typedef CEnginePrimitiveHandle second_type;
    long const first;                                     // +0x00
    CEnginePrimitiveHandle second;                        // +0x04
    ~pair();                                              // 0x004DD728
};
}
template void std::_Rb_tree<long, std::pair<long const, CEnginePrimitiveHandle>, std::_Select1st<std::pair<long const, CEnginePrimitiveHandle> >, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >::_M_erase(std::_Rb_tree_node<std::pair<long const, CEnginePrimitiveHandle> >*);
