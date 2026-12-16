#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;
    CWideString(const CWideString& other);                  // 0x0099B720
    ~CWideString();                                         // 0x0099B510
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};
class CChecksumCacheFile {
public:
    struct CEntry {                                          // 0x20 bytes, trivially copyable (checksum + CDateAndTime)
    public:
        unsigned long Data[8];
    };
};
typedef std::pair<const CWideString, CChecksumCacheFile::CEntry> V;
typedef std::_Rb_tree<CWideString, V, std::_Select1st<V>, std::less<CWideString>, std::allocator<V> > CPortTree;
template std::pair<CPortTree::iterator, bool> CPortTree::insert_unique(const V&);
