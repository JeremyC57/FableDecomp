// Leaf: ??1?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* MenuEntry;
typedef pair<MenuEntry const,pair<CWideString, long> > TradeEntry;
typedef _Rb_tree<MenuEntry, TradeEntry, _Select1st<TradeEntry>,
                 less<MenuEntry>, allocator<TradeEntry> > TradeTree;
template TradeTree::~_Rb_tree();
}
