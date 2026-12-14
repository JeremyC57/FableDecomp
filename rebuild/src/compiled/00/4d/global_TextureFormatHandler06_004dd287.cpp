//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00590f0b/respell/004dd287 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJJ@std@@@1@@Z
// Descriptive: STLport 4.6 integer map constructor chain from 004df86c.
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

typedef std::pair<const long,long> Entry;
typedef std::allocator<Entry> Alloc;
typedef std::less<long> Order;
typedef std::_Rb_tree_base<Entry,Alloc> Base;
typedef std::_Rb_tree<long,Entry,std::_Select1st<Entry>,Order,Alloc> Tree;

template std::_Rb_tree<long,Entry,std::_Select1st<Entry>,Order,Alloc>::_Rb_tree(const Order&,const Alloc&);
