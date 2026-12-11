// std::__copy_backward<vector<CCard*>*, vector<CCard*>*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport counted backward copy of 12-byte vector<CCard*> elements, returns the moved-back result
// Leaf: ??$__copy_backward@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// C32X run u1 (in place): the global CElement12 stand-in becomes the STLport 4.6 template it is. Body statements unchanged
//   (int for the old long distance, the tag by const reference as STLport passes it; neither changes a byte).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DC600, oracle length 66 bytes.
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: sub esi,0xc ; sub edi,0xc ; push esi ; mov ecx,edi ; call operator= ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
//
// STLport `__copy_backward(first, last, result, const random_access_iterator_tag&, _Distance*)`:
// `for (_Distance __n = __last - __first; __n > 0; --n) *--__result = *--__last; return __result;`. /Gr TU (__fastcall:
// first in ecx, last in edx, result and the two unnamed arguments on the stack, `ret 0Ch`). Each element is assigned
// through vector<CCard*>::operator= @ 0x007DC3F0 (out of line). Callers: vector<vector<CCard*> >::insert @ 0x007DCB10
// (call at 0x007DCB9E) and the unlanded wrapper at 0x007DC700 (call at 0x007DC70C).
class CCard;

namespace std {
template <class _Tp> class allocator { };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;                                          // +0x00
    _Tp* _M_finish;                                         // +0x04
    _Tp* _M_end_of_storage;                                 // +0x08
    vector& operator=(const vector& __x);                   // 0x007DC3F0 for vector<CCard*>
};

template <class _BidirectionalIter1, class _BidirectionalIter2, class _Distance>
_BidirectionalIter2 __fastcall __copy_backward(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                               _BidirectionalIter2 __result, const random_access_iterator_tag&,
                                               _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}

template vector<CCard*>* __fastcall __copy_backward(vector<CCard*>*, vector<CCard*>*, vector<CCard*>*,
                                                    const random_access_iterator_tag&, int*);
}
