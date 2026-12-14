//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005795c3 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXXZ
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace std {
typedef pair<const CCharString,unsigned long> Handle;
typedef _Rb_tree<CCharString,Handle,_Select1st<Handle>,less<CCharString>,allocator<Handle> > Handles;
template void Handles::clear();
}
