#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CWideString {
public:
    void* PStringData;
    CWideString(const CWideString& other);                  // 0x0099B720
    ~CWideString();                                         // 0x0099B510
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};
class CDateAndTime {
public:
    long          Year;                                     // +0x00
    unsigned long Month;                                    // +0x04
    unsigned long Day;                                      // +0x08
    unsigned long Hour;                                     // +0x0c
    unsigned long Minute;                                   // +0x10
    unsigned long Second;                                   // +0x14
    unsigned long Millisecond;                              // +0x18
    CDateAndTime();                                         // 0x009E9AB0
};
class CChecksumCacheFile {
public:
    struct CEntry {
    public:
        CDateAndTime  TimeStamp;                            // +0x00
        unsigned long Checksum;                             // +0x1c
    };
};

namespace std {
template CChecksumCacheFile::CEntry& map<CWideString, CChecksumCacheFile::CEntry, less<CWideString>, allocator<pair<const CWideString, CChecksumCacheFile::CEntry> > >::operator[](const CWideString&);
}
   // namespace std