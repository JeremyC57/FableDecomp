#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#include <stdlib.h>
#include <new>

class CWideStringData;
class CWideString {
public:
    CWideStringData* PStringData;
    ~CWideString();                                         // 0x0099B510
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

namespace std {
template vector<CHeroLogBook::CHeroLogBookEntry>::vector(const vector<CHeroLogBook::CHeroLogBookEntry>&);
template vector<CHeroLogBook::CHeroLogBookEntry>& map<CHeroLogBook::CHeroLogBookEntry::ECategory, vector<CHeroLogBook::CHeroLogBookEntry> >::operator[](const CHeroLogBook::CHeroLogBookEntry::ECategory&);
}
