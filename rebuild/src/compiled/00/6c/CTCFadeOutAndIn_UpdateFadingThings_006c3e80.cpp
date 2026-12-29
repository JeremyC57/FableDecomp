// CTCFadeOutAndIn::UpdateFadingThings() -- drop dead things from the fade list, then add the things carried by the parent and by every fading thing
// Leaf: ?UpdateFadingThings@CTCFadeOutAndIn@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C3E80, 184 bytes (+ int3 padding), thiscall `ret`.
// Callers: one site, 0x006C3F65 (CTCFadeOutAndIn::FrameUpdate 0x006C3F40, landed as `RemoveDeadFadingThings`).
// Callees: STLport find_if(.., CIsThingDead, const random_access_iterator_tag&) @ 0x006C4270 and
//   remove_copy_if(.., CIsThingDead) @ 0x006C4210 (both __fastcall `ret 8`, this chunk's row 37),
//   vector<CIntelligentPointer<CThing>>::erase(first, last) @ 0x004AC0F0,
//   CTCFadeOutAndIn::AddCarriedThingsOfThingToFadeList(const CThing&) @ 0x006C3CA0,
//   vector<CIntelligentPointer<CThing>> copy constructor @ 0x0062ED40 (landed), CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//   free @ 0x00BFEA14 (the STLport malloc allocator); the element destructor runs through vtable slot 0 with 0.
// Layout (Ego_r.pdb CTCFadeOutAndIn, 0x28): ParentThing +4 (CTCBase), FadingThings +0x18 (12-byte STLport vector of
//   8-byte CIntelligentPointer<CThing>).
// Shape: `if (!empty()) erase(remove_if(begin(), end(), CIsThingDead()), end());` (STLport remove_if inline: find_if, the
//   `first == last` early result, remove_copy_if from first + 1; the empty predicate and tag temporaries share the frame),
//   then the parent's carried things, then a local copy of the list walked by index (the trip count hoisted into a
//   down-counter) -- the copy's destructor inline: virtual element destructors, `if (start) free(start)`. 
// Model: the shared headers; FABLE_RETAIL_CTCFADEOUTANDIN_UPDATEFADINGTHINGS of engine/CTCFadeOutAndIn.h declares the two private members.
// Label correction: the catalog `Region_RemoveDeadThings` is descriptive; Ego_r.pdb names CTCFadeOutAndIn::UpdateFadingThings.
#include <stddef.h>
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_REMOVE_IF_INLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCFADEOUTANDIN
#define FABLE_RETAIL_CTCFADEOUTANDIN_UPDATEFADINGTHINGS
#include "engine/CTCFadeOutAndIn.h"
#include "stlport/position_algorithms.h"
class CIsThingDead {
public:
    CIsThingDead() { }
    bool operator()(const CIntelligentPointer<CThing>& thing) const;
};

namespace std {
// Out of line in retail, each with its own row: 0x006C4210, 0x004AC0F0.
template<> CIntelligentPointer<CThing>* FABLE_FASTCALL remove_copy_if(CIntelligentPointer<CThing>* first, CIntelligentPointer<CThing>* last,
    CIntelligentPointer<CThing>* result, CIsThingDead pred);
template<> CIntelligentPointer<CThing>* vector<CIntelligentPointer<CThing> >::erase(CIntelligentPointer<CThing>* first, CIntelligentPointer<CThing>* last);
// The sized base constructor and the copy constructor are called out of line in retail (0x0062ED90, 0x0062ED40). The text is STLport's; it stands
// here because VC7.1 keeps the local copy's bounds in registers only if it can see that the constructors do not keep the address.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template <class _Tp, class _Alloc>
#ifdef _MSC_VER
__declspec(noinline)
#endif
_Vector_base<_Tp, _Alloc>::_Vector_base(size_t n, const _Alloc& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
template <class _Tp, class _Alloc> vector<_Tp, _Alloc>::vector(const vector& x) : _Vector_base<_Tp, _Alloc>(x.size(), x.get_allocator())
{
    this->_M_finish = __uninitialized_copy((const _Tp*)x._M_start, (const _Tp*)x._M_finish, this->_M_start, __false_type());
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
}

void CTCFadeOutAndIn::UpdateFadingThings()
{
    if (!FadingThings.empty())
        FadingThings.erase(std::remove_if(FadingThings.begin(), FadingThings.end(), CIsThingDead()), FadingThings.end());
    AddCarriedThingsOfThingToFadeList(*ParentThing);
    std::vector<CIntelligentPointer<CThing> > things(FadingThings);
    for (unsigned int i = 0; i < things.size(); ++i)
        AddCarriedThingsOfThingToFadeList(*things[i].Get());
}