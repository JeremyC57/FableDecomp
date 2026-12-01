// std::remove_copy_if(CThing** first, CThing** last, CThing** result, CIsCreatureIsIntersecting pred) -- STLport remove_copy_if: copy every thing the owner creature does NOT intersect down to `result`, return the new end
// Leaf: ??$remove_copy_if@PAPAVCThing@@PAPAV1@VCIsCreatureIsIntersecting@@@std@@YIPAPAVCThing@@PAPAV1@00VCIsCreatureIsIntersecting@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00724A50, 61 bytes (64 with padding), `ret 8`.
// Label correction: the catalog "Position_CopyNonIntersecting" is descriptive; the body is STLport
//   `remove_copy_if(first, last, result, pred) { for (; first != last; ++first) if (!pred(*first)) { *result = *first;
//   ++result; } return result; }`, called by remove_if (inlined in 0x00724240, call site 0x00724267) as
//   `remove_copy_if(++next, last, first, pred)` (Ego_r.pdb `_Remove_if<CThing**, CIsCreatureIsIntersecting>`).
// Callee: CIsCreatureIsIntersecting::operator()(CThing*) const @ 0x007249C0 (called in place on the by-value predicate's argument slot).
// NF561 (2026-11-30, F559-4, one unit with 0x00724240 and 0x00724A90): the std:: template instance itself (std-scoped, NF530-7), the STLport 4.6
//   body of stlport/fable_containers.h (FABLE_RETAIL_STLP_REMOVE_COPY_IF) explicitly instantiated, so its self is the spelling the 0x00724240
//   port's inline remove_if calls. Was the global stand-in ?remove_copy_if@@YIPAPAVCThing@@PAPAV1@00VCIsCreatureIsIntersecting@@@Z.
// Convention: /Gr (link-time __fastcall): first in ecx (esi), last in edx (ebx), result and the 4-byte predicate on the stack; the
//   empty-range exit returns result straight from its slot.
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

class CThing;

class CIsCreatureIsIntersecting { public:              // 4 bytes (PDB)
    const CThing* Owner;                                // +0x00
    bool operator()(CThing* thing) const;               // 0x007249C0
};

template CThing** FABLE_FASTCALL std::remove_copy_if(CThing**, CThing**, CThing**, CIsCreatureIsIntersecting);
