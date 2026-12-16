#include "stlport/fable_map.h"
class CCharString {
public:
    const char* PString;
    CCharString(const CCharString& other);     // 0x0099EC30
};
class CWideString {
public:
    const unsigned short* PString;
    CWideString(const CWideString& other);     // 0x0099B720
};
typedef std::pair<const unsigned __int64, std::pair<CCharString, CWideString> > V;
typedef std::_Rb_tree<unsigned __int64, V, std::_Select1st<V>, std::less<unsigned __int64>, std::allocator<V> > CPortTree;
template CPortTree::_Link_type CPortTree::_M_create_node(const V&);
