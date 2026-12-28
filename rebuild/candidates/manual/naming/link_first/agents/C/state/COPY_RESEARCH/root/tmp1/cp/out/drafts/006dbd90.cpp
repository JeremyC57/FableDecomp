// std::__uninitialized_fill_n(CAttackHistoryCombo* first, unsigned int n, CAttackHistoryCombo const& x, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCAttackHistoryCombo@@IV1@@std@@YIPAVCAttackHistoryCombo@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DBD90, 48 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: caller 006dca50 std::vector<CAttackHistoryCombo>::_M_insert_overflow; binder ??$__uninitialized_fill_n@PAVCAttackHistoryCombo@@IV1@@std@@YIPAVCAttackHistoryCombo@@PAV1@IABV1@ABU__false_type@0@@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CAttackHistoryCombo.
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAttackHistoryCombo.h"
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)      // the copy constructor 0x004F9408 is compiled for size in Fable.exe; the text is STLport's
#endif
typedef pair<EAttackHistoryType, EDamageAttribute> CAttackHistoryPair;
// Inline-budget: FABLE_FORCEINLINE / __declspec(noinline) -- 0x004F9408 expands the element loop, and 0x006DBD90 calls 0x004F9408 at 0x006DBDA7.
template<> FABLE_FORCEINLINE CAttackHistoryPair*
__uninitialized_copy(const CAttackHistoryPair* first, const CAttackHistoryPair* last, CAttackHistoryPair* result, const __false_type&)
{
    CAttackHistoryPair* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
template<>
#ifdef _MSC_VER
__declspec(noinline)
#else
inline
#endif
vector<CAttackHistoryPair>::vector(const vector<CAttackHistoryPair>& x)
    : _Vector_base<CAttackHistoryPair, allocator<CAttackHistoryPair> >(x.size(), x.get_allocator())
{
    this->_M_finish = __uninitialized_copy((const CAttackHistoryPair*)x._M_start, (const CAttackHistoryPair*)x._M_finish, this->_M_start, __false_type());
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
template CAttackHistoryCombo* std::__uninitialized_fill_n<CAttackHistoryCombo*,unsigned int,CAttackHistoryCombo >(CAttackHistoryCombo*, unsigned int, CAttackHistoryCombo const&, std::__false_type const&);
