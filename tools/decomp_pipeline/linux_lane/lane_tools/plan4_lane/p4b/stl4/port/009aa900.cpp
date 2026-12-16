#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#include <new>
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;                                      // +0x00
    CWideString(const CWideString& other);                  // 0x0099B720
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};
namespace std {
template _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::iterator _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const CWideString&, _Rb_tree_node_base*);
}
