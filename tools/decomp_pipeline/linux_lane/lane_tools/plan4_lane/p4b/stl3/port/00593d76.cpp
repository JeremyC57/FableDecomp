#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CDateAndTime {
public:
    unsigned char _body[0x1c];                       // 0x1C bytes: the CWideString value follows at node + 0x2C
    bool operator<(const CDateAndTime& other) const; // 0x009E9B80
};
class CWideString {
public:
    void* PStringData;
};
typedef std::pair<const CDateAndTime, CWideString> V;
typedef std::_Rb_tree<CDateAndTime, V, std::_Select1st<V>, std::less<CDateAndTime>, std::allocator<V> > CPortTree;
template std::pair<CPortTree::iterator, bool> CPortTree::insert_unique(const V&);
