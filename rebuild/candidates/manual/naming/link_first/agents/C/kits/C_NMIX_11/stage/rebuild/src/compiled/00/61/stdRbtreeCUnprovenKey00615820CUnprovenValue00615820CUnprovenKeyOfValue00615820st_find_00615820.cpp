// std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*>, _Rb_tree::find(const ECategory&) -- STLport 4.6: walks down from the root to the lower bound; end() when the key found is greater
// Leaf: ??$find@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@2@@1@ABW4ECategory@CHeroLogBookEntry@CHeroLogBook@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00615820, 71 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CHeroLogBook.h"
namespace NUISystem { class CComponent; }

typedef std::pair<const CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*> CCategoryValue;
typedef std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, CCategoryValue, std::_Select1st<CCategoryValue>,
    std::less<CHeroLogBook::CHeroLogBookEntry::ECategory>, std::allocator<CCategoryValue> > CCategoryTree;
template CCategoryTree::iterator CCategoryTree::find<CHeroLogBook::CHeroLogBookEntry::ECategory>(const CHeroLogBook::CHeroLogBookEntry::ECategory&);
