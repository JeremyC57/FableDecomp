// _global::CopyBackward_PairAnimComponent_005e0a00(pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >*, pair<..>*, pair<..>*, const random_access_iterator_tag&, int*) -- SGI __copy_backward over the anim-component pairs
// Leaf: ??$__copy_backward@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@PAU12@H@std@@YIPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Leaf: __copy_backward
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0A00, length 94 bytes.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in
// ecx, last in edx, result + the tag reference + the distance pointer on the stack, `ret 0Ch`); count = (last - first)
// >> 3, both pointers step back one element, the moved-back result is returned.
// Identity: the manifest's `_Copy_backward<NGameText::CDataBankTextEntry*>` label is propagated; the 8-byte element is
// std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > of the surrounding sort TU (see 0x005E07F0, the
// __unguarded_linear_insert of the same pair two functions up): the implicit pair operator= stores the key first, then
// the inlined intrusive CIVCountedPointer::operator= (same-object skip, release through virtual slot 1 at refcount 0 and
// clear, adopt + add a reference).

namespace std {
template <class _T1, class _T2> struct pair;
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _It, class _Bi, class _Dist> _Bi __fastcall __copy_backward(_It, _It, _Bi, const random_access_iterator_tag&, _Dist*);
}
using std::random_access_iterator_tag;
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
    ~CIVCountedPointer()
    {
        if (Object)
            Object->Release();
    }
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


namespace std {
template <> PairAnimComponent* __fastcall __copy_backward(PairAnimComponent* first, PairAnimComponent* last, PairAnimComponent* result, const random_access_iterator_tag& tag, int* distance)
{
    for (int n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
}