// std::__copy<vector<CCard*>*, vector<CCard*>*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of 12-byte vector<CCard*> elements, returns the advanced result
// Leaf: ??$__copy@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// C32X run u1 (in place): the global CElement12 stand-in becomes the STLport 4.6 template it is. Body statements unchanged
//   (int for the old long distance, the tag by const reference as STLport passes it; neither changes a byte).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DC650, oracle length 66 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call CElement12_007dc3f0::operator= ; add esi,0xc ; add edi,0xc ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
//
// STLport `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)`:
// `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first; ++__first; ++__result; } return __result;`.
// /Gr TU (__fastcall: first in ecx, last in edx, result and the two unnamed arguments on the stack, `ret 0Ch`). Each
// element is assigned through vector<CCard*>::operator= @ 0x007DC3F0 (out of line). Callers:
// vector<vector<CCard*> >::erase @ 0x007DC8D0 (bound under this spelling) and the unlanded wrapper at 0x007DC720 (call at
// 0x007DC72C).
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

template <class _InputIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_InputIter __first, _InputIter __last, _OutputIter __result,
                              const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}

template vector<CCard*>* __fastcall __copy(vector<CCard*>*, vector<CCard*>*, vector<CCard*>*,
                                           const random_access_iterator_tag&, int*);
}
