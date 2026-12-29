// std::vector<CDefPointer<const CHeroAbilityDef> >::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport grow-and-insert: allocate max(2*size, size+fill_len) slots, copy the prefix, add-ref fill_len copies of x, copy the suffix unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FA10A, 176 bytes, `ret 14h`; caller: push_back 0x005FA3A5 (this chunk), used
//   by CTCInventoryAbilities::GetPrioritisedAbilityDefs 0x005F4B30.
// Callees: malloc 0x00BFEA0E (the inline allocate), __uninitialized_copy(first, last, result, const __false_type&)
//   0x005F79F7 and __uninitialized_fill_n(first, n, x, const __false_type&) 0x005F7A1D (landed; both `/Gr` `__fastcall`),
//   vector::_M_clear() 0x005F9F37 (landed; `_Destroy` of the old elements, then free).
// Shape: the header's STLport body, explicitly instantiated (as the landed 0x005B3275); frame-pointer size TU; the empty tags are homed in the high byte
//   of the `atend` slot (`lea eax,[ebp+1Bh]`), which needs the bodies of the two helpers visible.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
// Fidelity: scaffolding, not retail: full specializations with the shared bodies, token for token. An explicit instantiation takes the file's last optimisation state (tried), so the
// copies of 0x005F79F7 and 0x005F7A1D came out in frame-pointer form; here they equal their homes.
#pragma optimize("s", on)
namespace std {
template<> inline __declspec(noinline) CDefPointer<const CHeroAbilityDef>* __fastcall __uninitialized_copy(CDefPointer<const CHeroAbilityDef>* first,CDefPointer<const CHeroAbilityDef>* last,CDefPointer<const CHeroAbilityDef>* result,const __false_type&) {
    CDefPointer<const CHeroAbilityDef>* cur=result;for(;first!=last;++first,++cur) _Construct(&*cur,*first);return cur;
}
template<> inline __declspec(noinline) CDefPointer<const CHeroAbilityDef>* __fastcall __uninitialized_fill_n(CDefPointer<const CHeroAbilityDef>* first,unsigned int n,const CDefPointer<const CHeroAbilityDef>& x,const __false_type&) {
    CDefPointer<const CHeroAbilityDef>* cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur;
}
}
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<CDefPointer<const CHeroAbilityDef> >::_M_insert_overflow(CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>&, const std::__false_type&, unsigned int, bool);
