// CDefendingCombatantInfo::CCombatWheel::Update() -- rotate every ring by its delta and tick down each prong's blockage timer, unblocking at zero
// Leaf: ?Update@CCombatWheel@CDefendingCombatantInfo@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8560, length 71 bytes. No callees.
// Identity: Ego_r.pdb + FableWin.pdb ?Update@CCombatWheel@CDefendingCombatantInfo@@QAEXXZ; engine/CDefendingCombatantInfo.h
//   (FABLE_RETAIL_CCOMBATWHEEL_UPDATE) declares it at 0x006E8560 and the landed caller 0x006ECEA0 binds it. Was the local CCombatWheel /
//   CCombatRing / CProng model spelling ?Update@CCombatWheel@@QAEXXZ (NF554, 2026-11-30: ported onto the header).
// Layout (engine header, PDB; retail 12-byte vectors, CProng 28 bytes asserted): RotationAngle / DeltaRotation at +0 / +4, Prongs at +0x10
//   (Blocked +0, ProngBlockageTimer +0x10). Both loop bounds are re-read every iteration because the bodies store through pointers that
//   may alias them; the inner loop is the natural `if (timer > 0 && --timer == 0)`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATWHEEL_UPDATE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefendingCombatantInfo.h"

void CDefendingCombatantInfo::CCombatWheel::Update()
{
    for (std::vector<CCombatRing>::iterator ring = CombatRings.begin(); ring != CombatRings.end(); ++ring) {
        ring->RotationAngle += ring->DeltaRotation;
        for (std::vector<CProng>::iterator prong = ring->Prongs.begin(); prong != ring->Prongs.end(); ++prong) {
            if (prong->ProngBlockageTimer > 0) {
                if (--prong->ProngBlockageTimer == 0)
                    prong->Blocked = false;
            }
        }
    }
}
