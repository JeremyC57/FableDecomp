// Native map from inventory UI components to item quantities.
// Leaf: ??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@1@@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem {class CComponent;}
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,long> Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template Tree::_Rb_tree(const less<Key>&,const allocator<Entry>&);
}
