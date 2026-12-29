// std::vector::erase(iterator first, iterator last) -- (vector<CIntelligentPointer<const CThing> >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, run each vacated element's virtual destructor, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV3@0@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00738D70, 77 bytes, thiscall, `ret 8`, returns first.
// Identity: vector<CIntelligentPointer<const CThing> > -- proven; evidence: CTCSolidToThing::FrameUpdate 0x00770E80 erases this+0xC = Ego_r.pdb CTCSolidToThing::NotSolidToThings (vector<CIntelligentPointer<const CThing> >, +12 after the 12-byte CTCBase) with a key temporary of vtable 0x01237F1C .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (the same at 0x00770F20); CTCShotDefinitionBase::Update erases its HitThingsList, the same type; its __copy 0x00737D50 is a separate GetPItem/SetPItem instantiation.
// Label: the manifest's "CTCInterface_ProcessQueuedCalls" is propagated across byte-identical bodies; this is STLport 4.6
//   `vector::erase(iterator, iterator)` (8-byte elements: `add esi,8`).
// Callees: std::__copy<CIntelligentPointer<const CThing>*, CIntelligentPointer<const CThing>*, int> @ 0x00737D50 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference and `(int*)0` on the stack; retail homes the empty tag in the LIVE `first`
//   slot, which VC7.1 does only when it sees the same-TU __copy body never touches the tag, so the shared body stands in this unit, out of line), then CIntelligentPointer<const CThing>'s virtual destructor (vtable slot 0, `push 0 ; call [edx]`) per destroyed element.
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`.
// Model: the shared stlport/fable_containers.h (vector erase, __copy) and engine/CIntelligentPointer.h; explicit instantiation of the one member.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> Ptr;
template Ptr* std::vector<Ptr>::erase(Ptr*, Ptr*);
