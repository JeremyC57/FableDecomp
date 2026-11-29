// Leaf: ?OnAnimationLoaded@CCreatureAction_GetUpFromSitting@@QAEXXZ
#include "rebuild_abi.h"
// OnAnimationLoaded @ 0x008b6530  : [this+0x14] = [this+0x10] / 2 (signed) after helper()
struct CCreatureAction_GetUpFromSitting { char pad[0x10]; int m_a; int m_b; void OnAnimationLoaded(); };
// Naming (NF481 gen): 0x00859EF0 ?OnAnimationLoaded@CCombatActionBase@@MAEXXZ (was @FableBase_8b6530@4, MEMBER)
struct CCreatureAction_GetUpFromSitting;  // NF481: forward declaration
class CCombatActionBase { friend struct ::CCreatureAction_GetUpFromSitting; protected: virtual void OnAnimationLoaded(void); };  /* NF481: PDB declaration (bodiless, r3) */
void CCreatureAction_GetUpFromSitting::OnAnimationLoaded(){
    reinterpret_cast<CCombatActionBase*>(this)->CCombatActionBase::OnAnimationLoaded();
    m_b = m_a / 2;
}
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?OnAnimationLoaded@CCreatureAction_GetUpFromSitting@@UAEXXZ); evidence: RTTI vtable slot + PDB name set.
