// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace std {
typedef pair<const CCharString,unsigned long> Handle;
typedef _Rb_tree<CCharString,Handle,_Select1st<Handle>,less<CCharString>,allocator<Handle> > Handles;
template void Handles::_M_erase(_Rb_tree_node<Handle>*);
}
