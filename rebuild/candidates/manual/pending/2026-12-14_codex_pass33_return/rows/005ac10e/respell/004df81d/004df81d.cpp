// Native map from inventory UI components to item quantities.
// Leaf: ??0?$map@PAVCComponent@NUISystem@@JU?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem {class CComponent;}
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,long> Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template map<Key,long>::map();
}
