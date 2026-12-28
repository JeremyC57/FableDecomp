// std::vector::erase(iterator first, iterator last) -- (vector<CIntelligentPointer<CThing> >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, run each vacated element's virtual destructor, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AC0F0, 77 bytes, thiscall, `ret 8`, returns first.
// Identity: vector<CIntelligentPointer<CThing> > -- proven; evidence: Ego_r.pdb CTCHeroCentre::GetQuestCards(vector<CIntelligentPointer<CThing> >&) const clears its out-parameter with it (0x0077DBD2); its other callers erase CWorld::RegionLoadFollowers (CWorld::UpdateRegionLoad) and CTCInventoryQuests::DisplayQuests (OpenInventory / OpenInventoryPC), both vector<CIntelligentPointer<CThing> > in struct_layouts_egor; its __copy 0x004AA610 assigns through CBaseIntelligentPointer GetPItem/SetPItem 0x00A01B50/0x00A01B90.
// Label: the manifest's "std::vector::clear" is propagated across byte-identical bodies; this is STLport 4.6
//   `vector::erase(iterator, iterator)` (8-byte elements: `add esi,8`).
// Callees: std::__copy<CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, int> @ 0x004AA610 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference and `(int*)0` on the stack; retail homes the empty tag in the LIVE `first`
//   slot, which VC7.1 does only when it sees the same-TU __copy body never touches the tag, so the body is given here), then CIntelligentPointer<CThing>'s virtual destructor (vtable slot 0, `push 0 ; call [edx]`) per destroyed element.
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
namespace std {
typedef CIntelligentPointer<CThing> _Elem;
template vector<_Elem>::iterator vector<_Elem>::erase(vector<_Elem>::iterator, vector<_Elem>::iterator);
}