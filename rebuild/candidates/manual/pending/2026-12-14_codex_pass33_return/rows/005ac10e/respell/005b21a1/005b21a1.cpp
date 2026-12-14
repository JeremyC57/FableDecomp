// Original STLport red-black tree for inventory trade entries.
// Leaf: ?clear@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAEXXZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,std::pair<CWideString,long> > Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template void Tree::clear();
}
