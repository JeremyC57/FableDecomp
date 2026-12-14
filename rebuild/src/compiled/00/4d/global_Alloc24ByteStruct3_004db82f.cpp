//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/004db82f (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Native map from inventory UI components to item quantities.
// Leaf: ??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@J@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@1@@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem {class CComponent;}
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,long> Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template _Rb_tree_base<Entry,allocator<Entry> >::_Rb_tree_base(const allocator<Entry>&);
}
