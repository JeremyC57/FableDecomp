// CArray<std::pair<CCharString, CSymbolInfo> >::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7C70, length 152 bytes (+ int3 padding); reached from the landed CSymbolMap::RemoveUnusedMemory 0x009E5350 (`add ecx,4 ; jmp`, the
// CVectorMap<CCharString, CSymbolInfo> Data array) and two other CSymbolMap rows (0x009E5C52, 0x009E5DB5).
// Callees: vector::reserve 0x009E72C0 (on the temporary), vector::_M_range_insert(pos, first, last, forward_iterator_tag)
// 0x009E73F0, CArray::DeallocateMemory 0x009E7680, the range destroy 0x006FBCC0 (__fastcall first, last, tag), free 0x00BFEA14.
// Shape: the CArray<CMapInfo>::DeallocateUnusedMemory 0x0051B560 form: `capacity() > size()` computes the size first (ecx) and
// compares unsigned (`jbe`); the temporary's inline constructor zeroes its three words (immediate stores) after the size push;
// the hand-over detaches the old start/finish through `Exchange(slot, new)` and destroys + frees the old range (a real
// `swap(temp)` + inline temporary destructor keeps dead stores into the escaped temporary). Both empty tags share frame byte 3.
extern "C" void __cdecl free(void* p);                                           // 0x00BFEA14

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"                              // CSymbolMap::CSymbolInfo, 12 bytes
namespace std {
struct forward_iterator_tag { forward_iterator_tag() { } };
struct __false_type { __false_type() { } };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };                         // 0x10 bytes here (`sar 4`)
template <class _Tp> class allocator;
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x006FBCC0
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public:
    _Tp* _M_start; _Tp* _M_finish; _Tp* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    unsigned int capacity() const { return (unsigned int)(_M_end_of_storage - _M_start); }
    _Tp* begin() { return _M_start; }
    _Tp* end() { return _M_finish; }
    void reserve(unsigned int __n);                                                        // 0x009E72C0
    template <class _ForwardIterator>
    void _M_range_insert(_Tp* __pos, _ForwardIterator __first, _ForwardIterator __last, const forward_iterator_tag&);   // 0x009E73F0
    template <class _InputIterator>
    void insert(_Tp* __pos, _InputIterator __first, _InputIterator __last) { _M_range_insert(__pos, __first, __last, forward_iterator_tag()); }
};
}

template<class T> class CArray : public std::vector<T> { public:
    void DeallocateMemory();                                                               // 0x009E7680
    void DeallocateUnusedMemory();
};
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> SSymbolPair;

template<class P> P Exchange(P& slot, P value) { P old = slot; slot = value; return old; }

template<class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        temp.insert(temp.begin(), this->begin(), this->end());
        DeallocateMemory();
        T* p = Exchange(this->_M_start, temp._M_start);
        T* l = Exchange(this->_M_finish, temp._M_finish);
        this->_M_end_of_storage = temp._M_end_of_storage;
        std::__destroy_aux(p, l, std::__false_type());
        if (p)
            free(p);
    }
}
template void CArray<SSymbolPair>::DeallocateUnusedMemory();
