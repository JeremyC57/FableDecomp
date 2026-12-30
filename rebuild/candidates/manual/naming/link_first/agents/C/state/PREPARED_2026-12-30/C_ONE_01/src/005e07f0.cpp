// _global::UnguardedLinearInsert_PairAnimComponent_005e07f0(pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >*, pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >, CKeyPairCompareLess) -- SGI __unguarded_linear_insert over the anim-component pairs, ordered by key
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@U10@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Leaf: __unguarded_linear_insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E07F0, length 141 bytes.
// Identity: the manifest's `_Copy_backward<NGameText::CDataBankTextEntry*>` label is propagated and wrong -- this is the
// SGI `__unguarded_linear_insert(last, T val, Compare comp)` (`ret 0Ch` = the 8-byte value + the 4-byte empty
// comparator). Its TU neighbours are the std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > sort helpers
// with CKeyPairCompareLess (0x005E0940 _Push_heap, 0x005E1210 _Adjust_heap, 0x005E0C00 _Dest_val of that pair), so the
// element is that pair: a signed enum key (`cmp ; jge/jl`) and a one-word intrusive counted pointer whose pointee keeps
// its reference count at +4 and is freed through virtual slot 1 (CIVCountedPointeeBase, modelled as the landed
// 0x0083CE60 / 0x00BBC310).
// Shape: /Gr TU (__fastcall, last in ecx). The pair's implicit operator= stores the key, then the inlined
// CIVCountedPointer::operator= (same-object skip; release the old pointee and clear the slot; adopt and add a
// reference). After `*last = val` the by-value `val` is destroyed by this callee (the pointer's release with the
// pointee as `this`: `mov ecx,edi ; call [eax+4]`).
// Callees: none direct (virtual slot 1 of the pointee).
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Cmp> void __fastcall __unguarded_linear_insert(_It, _Tp, _Cmp);
}
enum EAnimComponent { ANIM_COMPONENT_NONE = 0 };
class CAnimComponentBase; template <class T> class CIVCountedPointer;

class CAnimComponentBase { public:                  // CIVCountedPointeeBase-derived
    virtual void Destroy(int flags);         // slot 0
    virtual void Delete();                   // slot 1 (+0x04)
    unsigned long IVRefCount;                // +0x04
    void Release()
    {
        if (--IVRefCount == 0)
            Delete();
    }
};

template <> class CIVCountedPointer<CAnimComponentBase> { public:                   // CIVCountedPointer<CAnimComponentBase>, 4 bytes
    CAnimComponentBase* Object;              // +0x00
    void Release()
    {
        CAnimComponentBase* old = Object;
        if (old) {
            old->Release();
            Object = 0;
        }
    }
    ~CIVCountedPointer() { Release(); }
    CIVCountedPointer<CAnimComponentBase>& operator=(const CIVCountedPointer<CAnimComponentBase>& other)
    {
        CAnimComponentBase* old = Object;
        if (old != other.Object) {
            if (old) {
                old->Release();
                Object = 0;
            }
            Object = other.Object;
            if (Object)
                ++Object->IVRefCount;
        }
        return *this;
    }
};

namespace std { template <> struct pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > {                   // std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >, 8 bytes
    EAnimComponent    first;                 // +0x00
    CIVCountedPointer<CAnimComponentBase> second;                // +0x04
}; }
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > PairAnimComponent;

template <> class CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > { public:                 // CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >
    bool operator()(const PairAnimComponent& a, const PairAnimComponent& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > CKeyPairCompareLess_T;

namespace std {
template <> void __fastcall __unguarded_linear_insert(PairAnimComponent* last, PairAnimComponent val, CKeyPairCompareLess_T comp)
{
    PairAnimComponent* next = last;
    --next;
    while (comp(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
}