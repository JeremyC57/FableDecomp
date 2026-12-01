// std::__find_if(CThing** first, CThing** last, CIsCreatureIsIntersecting pred, const random_access_iterator_tag&) -- STLport random-access find_if: return the first thing the owner creature intersects, testing four per pass then the remainder
// Leaf: ??$__find_if@PAPAVCThing@@VCIsCreatureIsIntersecting@@@std@@YIPAPAVCThing@@PAPAV1@0VCIsCreatureIsIntersecting@@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00724A90, 198 bytes, `ret 8`.
// Label correction: the catalog "Position_FindSortedInsertPoint" is descriptive; the body is STLport's unrolled
//   `__find_if(first, last, pred, random_access_iterator_tag)` (trip count (last - first) >> 2, four tests per pass,
//   then `switch (last - first) { case 3: case 2: case 1: }` falling through, default/0 returning last) for
//   CIsCreatureIsIntersecting (Ego_r.pdb `_Find_if<CThing**, CIsCreatureIsIntersecting>`); caller 0x00724240 (its inline remove_if).
// Callee: CIsCreatureIsIntersecting::operator()(CThing*) const @ 0x007249C0 (the predicate is passed by value and called in place on its
//   argument slot: `lea ecx,[esp+14h]`).
// NF561 (2026-11-30, F559-4, one unit with 0x00724240 and 0x00724A50): the std:: template instance itself (std-scoped, NF530-7), the STLport 4.6
//   body of stlport/fable_algorithm.h (FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS + _BODY, as the landed 0x005C0653 family) explicitly
//   instantiated, so its self is the spelling the 0x00724240 port's inline remove_if calls. Was the global stand-in
//   ?__find_if@@YIPAPAVCThing@@PAPAV1@0VCIsCreatureIsIntersecting@@ABUrandom_access_iterator_tag@@@Z (row-local tag and template).
// Convention: /Gr (link-time __fastcall): first in ecx (esi), last in edx (ebx), the 4-byte predicate and the tag reference on the stack.
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

class CThing;

class CIsCreatureIsIntersecting { public:              // 4 bytes (PDB)
    const CThing* Owner;                                // +0x00
    bool operator()(CThing* thing) const;               // 0x007249C0
};

template CThing** FABLE_FASTCALL std::__find_if(CThing**, CThing**, CIsCreatureIsIntersecting, const std::random_access_iterator_tag&);
