//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004dd19a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@1@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; }
typedef NUISystem::CComponent* ItemKey;
typedef std::pair<ItemKey const,long> Entry;
typedef std::allocator<Entry> EntryAllocator;
typedef std::less<ItemKey> Order;
typedef std::_Rb_tree<ItemKey,Entry,std::_Select1st<Entry>,Order,EntryAllocator> Tree;

template std::_Rb_tree<ItemKey,Entry,std::_Select1st<Entry>,Order,EntryAllocator>::_Rb_tree(
    const Order&, const EntryAllocator&);
