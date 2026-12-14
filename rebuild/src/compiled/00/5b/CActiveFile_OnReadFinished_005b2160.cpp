//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b2160 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* MenuEntry;
typedef pair<MenuEntry const,NUISystem::CList* > TradeEntry;
typedef _Rb_tree<MenuEntry, TradeEntry, _Select1st<TradeEntry>,
                 less<MenuEntry>, allocator<TradeEntry> > TradeTree;
template TradeTree::~_Rb_tree();
}
