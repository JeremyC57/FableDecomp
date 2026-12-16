#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include <new>
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;                                      // +0x00
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};

namespace std {
template pair<_Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::iterator, bool> _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::insert_unique(const CWideString&);
}
