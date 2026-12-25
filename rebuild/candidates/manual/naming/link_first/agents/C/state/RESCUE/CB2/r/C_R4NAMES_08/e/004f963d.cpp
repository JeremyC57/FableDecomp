// protected: void __thiscall std::vector<CAttackHistoryCombo, std::allocator<CAttackHistoryCombo>>::_M_clear(void)
// Leaf: ?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F963D, 35 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "fable_compiler.h"
#pragma optimize("s", on)

extern "C" void __cdecl free(void* block);         // 0x00BFEA14

namespace std {
struct __false_type { __false_type() { } };

template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x004E41C0

template <class _ForwardIterator>
FABLE_FORCEINLINE void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}

template <class _Tp> class allocator {
public:
    void deallocate(_Tp* __p, unsigned int) { if (__p) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _Tp, class A1 = allocator<_Tp > > class vector {
public:
    typedef _Tp* pointer;
    pointer _M_start;                                                   // +0x00
    pointer _M_finish;                                                  // +0x04
    _STLP_alloc_proxy<pointer, _Tp, allocator<_Tp> > _M_end_of_storage; // +0x08
    protected: void _M_clear(); public:
};
}

enum EAttackHistoryType { ATTACK_HISTORY_TYPE_0 };
enum EDamageAttribute { DAMAGE_ATTRIBUTE_0 };
struct SAttackHistoryEntry { EAttackHistoryType first; EDamageAttribute second; };   // pair<EAttackHistoryType, EDamageAttribute>

class CAttackHistoryCombo {                         // 16 bytes in retail (PDB 20: Dinkumware vector)
public:
    std::vector<SAttackHistoryEntry> AttackCombo;   // +0x00
    float Multiplier;                               // +0x0C
};

namespace std {
template <class _Tp, class A1>
void vector<_Tp, A1>::_M_clear()
{
    _Destroy(_M_start, _M_finish);
    _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
}

template void vector<CAttackHistoryCombo>::_M_clear();
}
