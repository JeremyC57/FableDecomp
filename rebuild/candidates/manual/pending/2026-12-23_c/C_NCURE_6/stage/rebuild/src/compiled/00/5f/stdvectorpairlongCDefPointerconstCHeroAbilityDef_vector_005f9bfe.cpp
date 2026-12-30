// std::vector<pair<long,CDefPointer<const CHeroAbilityDef> > >::vector(unsigned int n, const pair<long,CDefPointer<const CHeroAbilityDef> >& value, const allocator& a) -- STLport fill constructor: allocate n slots through _Vector_base and copy-construct value into each
// Leaf: ??0?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@2@@std@@QAE@IABU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@1@ABV?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9BFE, 44 bytes, `ret 0Ch`; caller: the CTCInventoryAbilities constructor
//   0x005F3BCF (the Abilities member, retail +0x160: vector<pair<long, CDefPointer<const CHeroAbilityDef> > >).
// Callees: _Vector_base(size_t, const allocator&) 0x005F885C (8-byte elements; same-TU body below), the out-of-line
//   `__uninitialized_fill_n(first, n, x, const __false_type&)` 0x005F9379 (landed; it placement-copies through the pair
//   copy constructor 0x005F8578).
// Label correction: the catalog `Vector_InitializeContent` is behavioural; the body is STLport
//   `vector(size_type n, const _Tp& value, const allocator_type& a) : _Vector_base(n, a)
//   { _M_finish = uninitialized_fill_n(_M_start, n, value); }` with the inline front end dispatching on __false_type.
// Shape: size TU (`#pragma optimize("s", on)`; VC7.1 gives this function its frame by itself, the frameless _Vector_base callee is
//   then right as well); the empty `__false_type`
//   temporary is homed in the high byte of n's slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::vector(unsigned int, const std::pair<long, CDefPointer<const CHeroAbilityDef> >&, const std::allocator<std::pair<long, CDefPointer<const CHeroAbilityDef> > >&);
