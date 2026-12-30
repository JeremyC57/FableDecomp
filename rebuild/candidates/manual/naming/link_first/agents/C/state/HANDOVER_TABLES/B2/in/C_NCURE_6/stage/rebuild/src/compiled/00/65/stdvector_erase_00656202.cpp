// std::vector::erase(iterator first, iterator last) -- (vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy the vacated tail through the out-of-line __destroy_aux, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656202, 55 bytes (size-optimised TU, frame pointer, odd entry), thiscall, `ret 8`, returns first.
// Identity: std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::erase(iterator, iterator) -- proven; evidence: its callers are 0x0064CCB3, reached from CPlayerGui::DrawPreparePrimitivesForEngine through [CPlayerGui+0x148] = PDrawStamina.Data (Ego_r.pdb +0x150), which erases [begin, end) of the vector at +0x34 after testing PreviousMaxStamina +0x44, the clear() 0x006567CF (the EH cleanup 0x00657037 of the CDrawHealth / CDrawStamina / CDrawAbilityButtons / CDrawQuickAccessIcons / CDrawMeleeActionButtonEffects / CStatBase constructors, whose Ego_r.pdb Effects members all are this vector) and the resize 0x00656F6D; Ego_r.pdb CDrawStamina::IncreaseEffects (+0x3C) is vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >; the 8-byte element's operator= 0x0065533C is GetPItem 0x00A01B50 + SetPItem 0x00A01B90 and its destructor is virtual; the PDB name sets hold vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::erase
//   Family G072 (seven byte-identical bodies, one COMDAT per T: retail has no ICF). Catalogue label "std::vector_assign_bodypartmesh" is propagated/behavioural.
// Callees: std::__copy<T*, T*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x006557FB (`__fastcall`: first in
//   ecx, last in edx, result / tag reference / null distance pointer on the stack, `ret 0Ch`; 0x8-byte elements, the element's
//   operator= 0x0065533C); std::__destroy_aux<T*>(first, last, const __false_type&) 0x0043F850 (`__fastcall`, `ret 4`; the element's virtual destructor, slot 0).
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` -- the family G067 body with __copy left out of line: both callees are same-TU noinline
//   `__fastcall` bodies that never touch their tag, so VC7.1 homes both tags in the live `first` slot ([ebp+0Bh]) as retail does.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE   // Inline-budget: erase calls __destroy_aux 0x0043F850 itself; without it VC7.1 calls _Destroy (52 for 55 bytes)
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
typedef CIntelligentPointer<NParticleEngine::CParticleEmitter> CEmitterPointer;
// The copy 0x0043F850 that Fable.exe keeps was compiled for speed (loop head aligned), this unit is compiled for size: a specialization with the header's
// text takes the mode in force here, a template instance would take the mode at the end of the file. Its body is in sight, so VC7.1 sees that the tag is not kept.
namespace std {
template<> inline void FABLE_FASTCALL __destroy_aux(CEmitterPointer* first, CEmitterPointer* last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
typedef std::vector<CEmitterPointer> CEmitterVector;
template CEmitterVector::iterator CEmitterVector::erase(CEmitterVector::iterator, CEmitterVector::iterator);
