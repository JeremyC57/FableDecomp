// std::vector::~vector() -- (vector<QuadricOptimiserInternals::COptimisedSubMesh >) STLport destructor: destroy every element (out of line), then free the block
// Leaf: ??1?$vector@VCOptimisedSubMesh@QuadricOptimiserInternals@@V?$allocator@VCOptimisedSubMesh@QuadricOptimiserInternals@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD83A0, 37 bytes (+ int3 padding to 48), thiscall, plain `ret`.
// Identity (proven): vector<QuadricOptimiserInternals::COptimisedSubMesh >::~vector; evidence: its only caller is the scalar deleting destructor 0x00AD88C0 of QuadricOptimiserInternals::COptimisedMesh (vtable 0x0129F048, RTTI .?AVCOptimisedMesh@QuadricOptimiserInternals@@) on this+4 -- Ego_r.pdb's COptimisedMesh::SubMeshes, CArray<QuadricOptimiserInternals::COptimisedSubMesh>; its __destroy_aux is the landed __destroy_aux<COptimisedSubMesh*> 0x00AD7DC0. A CArray<T> destructor would have the same body (Review at landing, as H071's 0x00787340)
// Label: the manifest's "OnReadFinished" is propagated (family H077: six destroy-and-free bodies with an out-of-line __destroy_aux --
//   STLport ~vector (with the inline ~_Vector_base) and the protected _M_clear() that _M_insert_overflow calls have the same
//   code; retail has no identical-code folding, so each address is one (function, element) pair).
// Callees: __destroy_aux<QuadricOptimiserInternals::COptimisedSubMesh*> 0x00AD7DC0 (`__fastcall`, `ret 4`: first ecx, last edx, the __false_type tag by address),
//   free 0x00BFEA14 (allocator::deallocate behind its null test).
// Body: STLport 4.6 -- `_Destroy(_M_start, _M_finish)` then the block freed when non-null. __destroy_aux has the STLport body over the
//   real members of COptimisedSubMesh, as in its row 0x00AD7DC0; VC7.1 keeps the call. The empty tag lives in the `push ecx` slot.
extern "C" void __cdecl free(void* block);                   // 0x00BFEA14


namespace std {
struct __true_type { __true_type() { } };
struct __false_type { __false_type() { } };
template <class _Tp> struct __type_traits { typedef __false_type has_trivial_destructor; };

template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _ForwardIterator>
inline void __destroy_aux(_ForwardIterator, _ForwardIterator, const __true_type&) { }
template <class _Tp> inline void _Destroy(_Tp* __first, _Tp* __last)
{
    typedef typename __type_traits<_Tp>::has_trivial_destructor _Trivial_destructor;
    __destroy_aux(__first, __last, _Trivial_destructor());
}
template <class _Tp> class allocator {
public:
    allocator() { }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc> class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base() : _M_start(0), _M_finish(0) { _M_end_of_storage._M_data = 0; }
    ~_Vector_base()
    {
        if (_M_start != 0)
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
    _Tp* _M_start;                                              // +0x00
    _Tp* _M_finish;                                             // +0x04
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;     // +0x08
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
};
}
class CCharString {
public:
    void* PStringData;
    ~CCharString();                                         // 0x0099EAE0
};
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals {

class COptimisedPrimitive;

class COptimisedBone {                                      // 16 bytes
public:
    CCharString BoneName;                                   // +0x0
    long        Parent;                                     // +0x4
    bool        Remapped;                                   // +0x8
    long        NewIndex;                                   // +0xC
};

class COptimisedSubMesh {                                   // 0x18 bytes in retail
public:
    std::vector<CCountedPointer<COptimisedPrimitive> > Primitives;   // +0x00
    std::vector<COptimisedBone>                        Bones;        // +0x0C
};

} // namespace QuadricOptimiserInternals

namespace std {
template <> void __fastcall __destroy_aux<CCountedPointer<QuadricOptimiserInternals::COptimisedPrimitive>*>(
    CCountedPointer<QuadricOptimiserInternals::COptimisedPrimitive>*, CCountedPointer<QuadricOptimiserInternals::COptimisedPrimitive>*,
    const __false_type&);                                                               // 0x00AD37E0
}

template std::vector<QuadricOptimiserInternals::COptimisedSubMesh, std::allocator<QuadricOptimiserInternals::COptimisedSubMesh > >::~vector();
