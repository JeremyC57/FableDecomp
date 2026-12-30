// std::vector<std::pair<unsigned long, CAnimationEntry> >::operator=(const vector&) -- STLport 4.6 _vector.c vector assignment (CAnimationSet::Anims)
// Leaf: ??4?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471865, 239 bytes, `ret 4`; element size 0x14 bytes. Caller: CAnimationSet::operator= 0x00471832.
// Callees: _M_allocate_and_copy 0x0047197A, _M_clear 0x00471A4F, __copy_ptrs 0x004719CE, __destroy_aux 0x00454404,
//   CAnimationEntry::CAnimationEntry(const CAnimationEntry&) 0x00471954. Form of the landed 0x0046ED15.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "rebuild_abi.h"
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
class CAnimationEntry {
public:
    CAnimationEntry(const CAnimationEntry& other);              // 0x00471954
    CAnimationEntry& operator=(const CAnimationEntry& other);
    ~CAnimationEntry();
    unsigned char _body[0x10];
};
namespace std {
template <> struct pair<unsigned long, CAnimationEntry> {       // member-wise copy, expanded in place as in 0x0047197A
    unsigned long   first;
    CAnimationEntry second;
    FABLE_FORCEINLINE pair(const pair& other) : first(other.first), second(other.second) { }
};
}
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template std::vector<CEntryPair>& std::vector<CEntryPair>::operator=(const std::vector<CEntryPair>&);
