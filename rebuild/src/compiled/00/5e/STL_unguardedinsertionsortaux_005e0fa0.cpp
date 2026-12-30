// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@00V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// std::__unguarded_insertion_sort_aux(std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* first, std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* last, std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >*, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > comp) -- STLport unguarded insertion sort of anim-component map entries: each element goes through __unguarded_linear_insert(i, _Tp(*i), comp)
// Leaf: std::__unguarded_insertion_sort_aux
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0FA0, 59 bytes (+ padding to 64), `ret 8` (__fastcall /Gr algorithm TU: first in ecx ->
//   esi, last in edx -> ebx, the null value-type pointer and the empty comparator on the stack).
// Callees: 0x005E07F0 __unguarded_linear_insert (landed, same instantiation).
// Instantiation: the CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > sort of the anim-component TU.
// Shape: STLport `for (i = first; i != last; ++i) std::__unguarded_linear_insert(i, _Tp(*i), comp);` -- the pair's explicit
//   copy constructor builds the by-value element in the argument area (`sub esp,8 ; mov ecx,esp`: the key, then the
//   pointee with its count bumped behind a null test); the comparator, loaded once into edi, is pushed first.
// Label correction: catalogued as `_Copy_impl<CComplexNumber*,CComplexNumber*>` (propagated).
#include "fable_compiler.h"
enum EAnimComponent { ANIM_COMPONENT_NONE = 0 };

class CAnimComponentBase { public:                                // CIVCountedPointeeBase-derived: vptr, reference count at +4
    virtual void v00();
    virtual void Delete();                                 // slot 1 (+0x04): destroy on the last reference
    long IVRefCount;                                       // +0x04
};

template <class T> class CIVCountedPointer { public:              // one word: the intrusively counted object
    T* Object;
    CIVCountedPointer(const CIVCountedPointer& other) : Object(other.Object)
    {
        if (Object)
            ++Object->IVRefCount;
    }
    FABLE_FORCEINLINE void Release()
    {
        T* object = Object;
        if (object) {
            if (--object->IVRefCount == 0)
                object->Delete();
            Object = 0;
        }
    }
    ~CIVCountedPointer() { Release(); }
    CIVCountedPointer& operator=(const CIVCountedPointer& other)
    {
        if (Object != other.Object) {
            Release();
            Object = other.Object;
            if (Object)
                ++Object->IVRefCount;
        }
        return *this;
    }
};

namespace std {
template <class T1, class T2> struct pair {                // STLport pair: explicit memberwise copy constructor
    T1 first;
    T2 second;
    pair(const pair& other) : first(other.first), second(other.second) { }
};
}
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > SAnimComponentPair;   // 8 bytes

template <class K, class V> class CKeyPairCompareLess { public:   // empty, passed by value
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > TAnimComponentLess;

namespace std {
template <class _It, class _Tp, class _Cmp> void __fastcall __unguarded_linear_insert(_It, _Tp, _Cmp);
}

namespace std {
template <class _It, class _Tp, class _Cmp> void __fastcall __unguarded_insertion_sort_aux(_It, _It, _Tp*, _Cmp);
template <> void __fastcall __unguarded_insertion_sort_aux(SAnimComponentPair* first, SAnimComponentPair* last, SAnimComponentPair*, TAnimComponentLess comp)
{
    for (SAnimComponentPair* i = first; i != last; ++i)
        std::__unguarded_linear_insert(i, SAnimComponentPair(*i), comp);
}
}
