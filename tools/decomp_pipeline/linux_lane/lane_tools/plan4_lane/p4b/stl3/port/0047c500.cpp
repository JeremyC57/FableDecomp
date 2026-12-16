#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;
};
class CHeroLogBook {
public:
    class CHeroLogBookEntry {
    public:
        enum ECategory { CATEGORY_NONE };
        CWideString Name;                                   // +0x00
        CWideString AbbreviatedName;                        // +0x04
        CWideString Content;                                // +0x08
    };
};
typedef std::pair<const CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry> > V;
typedef std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, V, std::_Select1st<V>, std::less<CHeroLogBook::CHeroLogBookEntry::ECategory>, std::allocator<V> > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const V&, std::_Rb_tree_node_base*);
