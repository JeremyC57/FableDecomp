// std::vector<CPrizeScoreDef>::_M_fill_insert(CPrizeScoreDef* pos, unsigned int n, const CPrizeScoreDef& x) -- STLport vector insert(pos, n, x) for the 48-byte prize score defs: shift the tail in place when capacity allows, else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@QAEXPAVCPrizeScoreDef@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EDB3E, 349 bytes, thiscall `ret 0Ch`, ebp frame (the size-optimised /Gr defs TU).
//   The catalog label "Vector_InsertRange_CCardDef" is wrong twice over: a fill insert, and the element is CPrizeScoreDef
//   (x_copy's vtable 0x012437D4 is CPrizeScoreDef's in rtti-vtables.tsv; manifest 0x004EDC9B "CCardDef::CCardDef" is
//   its copy constructor).
// Callees: CPrizeScoreDef copy constructor @ 0x004EDC9B (out of line: the implicit one under "s"), _Construct @ 0x004EAC30
//   (__fastcall), __copy_backward_ptrs @ 0x004EDCC2 (__fastcall, tag zero-stored with `stosb`), CDefClassBase::operator=
//   @ 0x00431F10 (the inline fill), uninitialized_fill_n @ 0x004EDDF9 (tag-less, __fastcall), the base destructor
//   @ 0x009FC550 after the inline CDefPointeeBase destructor's vtable store 0x01230BA0, _M_insert_overflow @ 0x004EDD13.
// Layout: CPrizeScoreDef (Ego_r.pdb, 0x30 = `push 30h ; pop ecx ; idiv`): CDefClassBase (0x25 bytes, byte-packed) +
//   Score +0x28 + Mult +0x2C: engine/CPrizeScoreDef.h with its whole class table.
// Shape: STLport 4.6 `_M_fill_insert` verbatim under `optimize("y", off)` + `optimize("s", on)`; helpers retail inlined are
//   `__forceinline`, the out-of-line ones declarations (which keeps the zero-filled tag stores).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPRIZESCOREDEF_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CPrizeScoreDef.h"
namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the "y" pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// class without a frame, as their homes 0x004EDC9B and 0x004EAC59 have none.
void FirstUse(CPrizeScoreDef* object, const CPrizeScoreDef& other) { object->CPrizeScoreDef::CPrizeScoreDef(other); }
}
#pragma optimize("y", off)
#pragma optimize("s", on)

inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
struct __false_type { };
template <class _Tp> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type is_POD_type;
};

template <class _Tp> class allocator { public: allocator() { } };
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val);           // 0x004EAC30

template <class _InputIter, class _ForwardIter>
FABLE_FORCEINLINE _ForwardIter __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result,
                                                const __false_type&)
{
    _ForwardIter __cur = __result;
    for ( ; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x);    // 0x004EDDF9

template <class _BidirectionalIter1, class _BidirectionalIter2>
_BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                    _BidirectionalIter2 __result, const __false_type&);  // 0x004EDCC2

template <class _ForwardIter, class _Tp>
FABLE_FORCEINLINE void fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val)
{
    for ( ; __first != __last; ++__first)
        *__first = __val;
}

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    typedef typename __type_traits<_Tp>::has_trivial_assignment_operator _TrivialAss;
    typedef typename __type_traits<_Tp>::is_POD_type _IsPODType;
    protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);                               // 0x004EDD13
    public:
    void _M_fill_insert(pointer __position, size_type __n, const _Tp& __x);
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(pointer __position, size_type __n, const _Tp& __x)
{
    if (__n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= __n) {
            _Tp __x_copy = __x;
            const size_type __elems_after = this->_M_finish - __position;
            pointer __old_finish = this->_M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, _TrivialAss());
                fill(__position, __position + __n, __x_copy);
            } else {
                uninitialized_fill_n(this->_M_finish, __n - __elems_after, __x_copy);
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        } else
            _M_insert_overflow(__position, __x, _IsPODType(), __n);
    }
}

template void vector<CPrizeScoreDef>::_M_fill_insert(CPrizeScoreDef*, unsigned int, const CPrizeScoreDef&);
}