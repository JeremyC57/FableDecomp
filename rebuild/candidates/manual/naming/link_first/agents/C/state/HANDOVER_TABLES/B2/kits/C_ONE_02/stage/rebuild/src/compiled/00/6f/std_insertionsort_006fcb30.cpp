// std::__insertion_sort(SKeyedEvents* first, SKeyedEvents* last, CKeyPairCompareLess comp)
// Leaf: ??$__insertion_sort@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCB30, 81 bytes, `ret 4` (/Gr).
// Label correction: catalog "AnimEvent_DeleteAll" -> std::__insertion_sort of the keyed event vector.
// Callees: CSmallVector::Copy 0x006FB5C0 (the value copy), __linear_insert 0x006FC3E0.
// Shape: `for (i = first + 1; i != last; ++i) __linear_insert(first, i, T(*i), comp);` with the copy built in the
//   argument slot.
void __cdecl operator delete[](void* block);   // MSVCR71 import thunk 0x00BFEB1C

namespace NAnimationEvents { class CEvent { public: long m_a, m_b; }; }

template<class T, int N> class CSmallVector { public:
    T* Start;                                   // +0x00
    int Size;                                   // +0x04
protected:
    void Copy(const CSmallVector& other);       // 0x006FB5C0
public:
    CSmallVector(const CSmallVector& other) : Start(0), Size(0) { Copy(other); }
    CSmallVector& operator=(const CSmallVector& other)
    {
        if (&other != this)
            Copy(other);
        return *this;
    }
protected:
    void Clear()
    {
        delete[] Start;
        Start = 0;
        Size = 0;
    }
public:
    ~CSmallVector() { Clear(); }
};

namespace std { template<class K, class V> struct pair {
    K first;
    V second;
}; }

typedef std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > SKeyedEvents;

template<class K, class V> class CKeyPairCompareLess {                 // empty; passed in a 4-byte slot
public:
    bool operator()(const SKeyedEvents& a, const SKeyedEvents& b) const { return a.first < b.first; }
};

typedef SKeyedEvents TEntry;
typedef CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > TLess;
namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp);
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last) return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, TEntry(*__i), __comp);
}
template void __fastcall __insertion_sort<TEntry*, TLess>(TEntry*, TEntry*, TLess);
}
