// CThingCreatureBase::GetCombatManager @ 0x00661ec0  (retail: e8eb5be6ff 8b404c c3)
// Leaf: ?GetCombatManager@CThingCreatureBase@@QBEABVCCombatManager@@XZ
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from
//   ?CThingCreatureBase__GetCombatManager@@YIPAVCCombatManager@@PAVCThingCreatureBase@@@Z to the Ego_r.pdb + FableWin.pdb spelling
//   ?GetCombatManager@CThingCreatureBase@@QBEABVCCombatManager@@XZ that the landed caller(s) already bind (wrong binding: they bound a non-
//   row pick-any copy). The row emits the body from the copy owner 0x00662410's own declarations as the pick-any COMDAT through the address-
//   of helper (rule-3 inline + address-of home); comdat_cmp IDENTICAL to 0x00662410's copy, grade RELOCATION_MATCH.
// Cleanup: carries the copy owner's row-local model of CCombatManager, CThingCreatureBase (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
//
// Retail disasm:
//   call   <helper>          ; rel32, relocation-masked -> returns object ptr in eax
//   mov    eax,[eax+0x4c]    ; load CombatManager* from returned object +0x4c
//   ret
//
// The accessor forwards through a helper (a tail-of-this-only call whose result
// lands in eax), then dereferences +0x4c on that result. Modeled as __fastcall so
// 'this' arrives in ecx exactly as thiscall; the helper is declared extern so the
// call/rel32 is relocation-masked.
//
// VC7.1 (MSVC 2003) constraints honored: no C++11, plain scalars, 0 not nullptr.
#include "engine/CWorld.h"
class CThingCreatureBase;
class CCombatManager { public:
    bool IsAttacker(const CThingCreatureBase& creature) const;    
};
#include "engine/CThing.h"
class CThingCreatureBase : public CThing {
public:
    const CCombatManager& GetCombatManager() const
    {
        return *const_cast<CThingCreatureBase*>(this)->GetWorld().PThingCombatManager_ptr;
    }
    bool IsInMeleeAsAttacker() const;
};

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CThingCreatureBase::GetCombatManager so this object emits it out of
// line as a pick-any COMDAT (retail 0x00661EC0 is that out-of-line copy). Internal to this TU; never called.
const CCombatManager& (CThingCreatureBase::* ReferenceGetCombatManager())() const
{
    return &CThingCreatureBase::GetCombatManager;
}
}