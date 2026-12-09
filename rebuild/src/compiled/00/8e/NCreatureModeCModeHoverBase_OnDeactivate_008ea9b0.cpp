// NCreatureMode::CModeHoverBase::OnDeactivate() -- vtable slot 6 (inherited by CModeWalkInAllDirections): the base deactivation (mode no longer active), then the hover particle effect is killed if it is still alive
// Leaf: ?OnDeactivate@CModeHoverBase@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EA9B0, 53 bytes (+11 int3 padding).
// Name: FableWin.pdb ?OnDeactivate@CModeHoverBase@NCreatureMode@@UAEXXZ. The catalog label CModeWalkInAllDirections::vfunc_6
// comes from slot 6 of the vtable 0x012687AC (rtti-vtables.tsv), whose slot 2 is the landed CModeHoverBase::AnimUpdate
// 0x008EAC30: CModeWalkInAllDirections declares no OnDeactivate (PDB), so slot 6 is the hover base's.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times), CThing::Kill(bool) @ 0x004C9B80.
// Layout: CTCCreatureModeManager::CModeBase Active +0x18 (as the landed CModeBase::FrameUpdate 0x0073AC50);
// CModeHoverBase PParticleEffect (CIntelligentPointer<CThing>) +0x38 = Ego_r.pdb +0x44 less the 4-byte-smaller retail
// HoverStates vector and the 8-byte-smaller retail AnimQueue list. Dead = bit 0 of the thing's +0x91.
// Shape: the inline CModeBase::OnDeactivate (`Active = false`, a byte store before anything else), then the landed
// IS_THING_ALIVE(const CBaseIntelligentPointer&) inline from CModeOutOfActionBase::OnDeactivate 0x008D8F30 (the
// pointer's address in esi for all three GetPItem calls) and `Kill(true)`. Plain `ret`.
#include "engine/CThing.h"
// Port (agent DEF63, run hover2): the row-local CModeBase / CModeHoverBase -> the shared engine/CTCCreatureModeManager.h
//   (FABLE_RETAIL_CMODEBASE_ONDEACTIVATE_INLINE, the inline `Active = false` of 0x008E74F0) and engine/NCreatureMode_CModeHoverBase.h. Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_ONDEACTIVATE_INLINE
#include "fable_string.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

namespace NCreatureMode {

void CModeHoverBase::OnDeactivate()
{
    CModeBase::OnDeactivate();
    if (IS_THING_ALIVE(PParticleEffect))
        PParticleEffect.Get()->Kill(true);
}

} // namespace NCreatureMode
