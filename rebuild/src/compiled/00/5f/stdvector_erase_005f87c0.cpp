// std::vector::erase(iterator position) -- (vector<pair<long, EHeroAbility> >) STLport single-element erase: when position is not the last element, assign the tail [position + 1, finish) down onto it through the out-of-line __copy; drop finish by one element (trivial destructor); return position
// Leaf: ?erase@?$vector@U?$pair@JW4EHeroAbility@@@std@@V?$allocator@U?$pair@JW4EHeroAbility@@@std@@@2@@std@@QAEPAU?$pair@JW4EHeroAbility@@@2@PAU32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F87C0, 42 bytes (+ int3 padding to 44), thiscall, `ret 4`, returns position.
// Identity (proven): vector<pair<long, EHeroAbility> >::erase(iterator); evidence: its callers are CTCInventoryAbilities::SetAbilityToButton 0x005F6423 (twice), erasing this+0x16C = Ego_r.pdb CTCInventoryAbilities::AbilityButtons, a CVectorMap<long, EHeroAbility, CKeyPairCompareLess<long, EHeroAbility> > whose base is vector<pair<long, EHeroAbility> > (the PDB name sets hold that vector's erase); 8-byte stride (key compared, value searched at +4); __copy 0x005F7B9B.
// Label: the manifest's "GetNewTreeNode" is propagated across byte-identical bodies (family H014: seven rows that differ only in
//   the element stride (here 8 bytes: `lea ecx,[edi+8h]`, `add [esi+4],-8h`) and the __copy call; retail has
//   no identical-code folding, so each address is one instantiation); this is STLport 4.6 `vector::erase(iterator)`.
// Callees: std::__copy<pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, int> @ 0x005F7B9B (`__fastcall`: position + 1 in ecx, finish in edx; position, the
//   `random_access_iterator_tag` reference -- homed in the dead high byte of the position argument slot -- and
//   `(int*)0` on the stack).
// Body: STLport 4.6 `if (__position + 1 != end()) __copy_ptrs(__position + 1, _M_finish, __position, _TrivialAss());
//   --_M_finish; _Destroy(_M_finish); return __position;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)`; __copy is a same-TU noinline body (retail's sits a few hundred bytes
//   earlier in the same TU).
// Pragma: optimize("s", on) -- a frame-pointer size TU (`push ebp ; mov ebp,esp`).
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template std::pair<long, EHeroAbility>* std::vector<std::pair<long, EHeroAbility> >::erase(std::pair<long, EHeroAbility>*);
