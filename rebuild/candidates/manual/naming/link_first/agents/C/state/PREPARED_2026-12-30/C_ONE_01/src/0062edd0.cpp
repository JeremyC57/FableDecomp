// CRetailVector_CCountedPointer_0062edd0::CRetailVector_CCountedPointer_0062edd0(const CRetailVector_CCountedPointer_0062edd0&) -- std::vector<CCountedPointer> copy constructor
// Leaf: ??0?$vector@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@V?$allocator@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062EDD0, length 80 bytes.
// Callees: the vector base constructor @ 0x0062EE20 (zero the three pointers, allocate n elements, set
// first/last/end), the element placement copy @ 0x0062EE60 (`__fastcall`, destination in ecx, source in
// edx: copy both dwords and bump the count).
// The manifest label (CCombatWheel::ResetRings) is propagated; this body is a 8-byte-element vector copy
// (caller: CCreatureActionBase::CCreatureActionBase @ 0x0062EBC0; the element copy is the CCountedPointer shape). Shape: base-constructed with other.size() and a copied allocator (an empty temporary
// homed in the dead `other` argument slot), then uninitialized_copy into `first` with other's bounds in
// callee-saved registers, and the running destination stored as `last`. Named by what it does.
template <class T0> class CCountedPointer;
namespace NCreatureAction { class CActionEventBase; }
namespace std { template <class T0, class T1> class _Vector_base; }
namespace std { template <class T0> class allocator; }
namespace std { template <class T0, class T1> class vector; }
// The callee with its own name, declared without a layout; the calls below go to it through casts.
namespace std { template <class T0, class T1> void __fastcall _Construct(CCountedPointer<NCreatureAction::CActionEventBase>*, CCountedPointer<NCreatureAction::CActionEventBase> const&); }
namespace std { template <> class allocator<CCountedPointer<NCreatureAction::CActionEventBase> > { public: allocator() { } }; }   // empty; the user constructor keeps the temporary store-free

struct CCountedPointer_Row {                                    // CCountedPointer<T> {object, count block}
    unsigned char _body[0x8];
};

   // 0x0062EE60

namespace std { template <> class _Vector_base<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > > { public:
    CCountedPointer_Row* first;
    CCountedPointer_Row* last;
    CCountedPointer_Row* end_of_storage;
    _Vector_base(unsigned int n, const std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> >& allocator);   // 0x0062EE20
}; }

namespace std { template <> class vector<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > > : public std::_Vector_base<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > > { public:
    vector(const std::vector<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > >& other);
    unsigned long size() const { return (unsigned long)(last - first); }
    std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > get_allocator() const { return std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> >(); }
}; }

// SGI uninitialized_copy for a non-trivial element type: placement-copy each element, return the end.
static inline CCountedPointer_Row* UninitializedCopy_CCountedPointer(const CCountedPointer_Row* first, const CCountedPointer_Row* last, CCountedPointer_Row* result)
{
    for (; first != last; ++first, ++result)
        std::_Construct<CCountedPointer<NCreatureAction::CActionEventBase>, CCountedPointer<NCreatureAction::CActionEventBase> >((CCountedPointer<NCreatureAction::CActionEventBase>*)result, (CCountedPointer<NCreatureAction::CActionEventBase> const&)(*first));
    return result;
}

std::vector<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > >::vector(const std::vector<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > >& other)
    : std::_Vector_base<CCountedPointer<NCreatureAction::CActionEventBase>, std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > >(other.size(), other.get_allocator())
{
    last = UninitializedCopy_CCountedPointer(other.first, other.last, first);
}