// NCreatureMode::CModeHoverBase::AnimUpdate(CAnimateThing&) -- the hover mode's per-frame animation update: refreshes the hover animation
// Leaf: ?AnimUpdate@CModeHoverBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EAC30, 8 bytes: `call 0x008EA9F0 ; ret 4` (this passes through in ecx; the
//   argument is not used).
// wfr3 C04 (u23, 2026-12-01): was the generated stand-in ?vfunc_2@CClass_008eac30@@QAEXJ@Z calling ?Method@CClass_008eac30@@QAEXXZ.
//   Identity: Ego_r.pdb ?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ (0x00910F30) is the landed 0x008EA9F0 self, and the
//   next function in Ego_r.pdb (0x00911190) and FableWin.pdb (0x02AD11B0) is ?AnimUpdate@CModeHoverBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z,
//   a virtual taking one reference: retail's `ret 4` thiscall forwarder that ignores its argument, under the catalog's
//   CModeHoverBase_AnimUpdate label. Rename inside the row-local model (R522-7): CModeHoverBase has no engine header; the
// Port (agent DEF63, run hover2; PRIORITY beh71, the landing_beh68_uTD DEBT "~21 row-local CModeHoverBase models"): the row-local
//   NCreatureMode::CModeHoverBase -> the shared engine/NCreatureMode_CModeHoverBase.h (slot 2 as declared there; UpdateHoverAnim declared
//   there under the add-only opt-in FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM, private non-virtual as both PDBs have it), with the hover1 macro set. Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM
#include "fable_string.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
class CAnimateThing;

namespace NCreatureMode {

void CModeHoverBase::AnimUpdate(CAnimateThing&)
{
    UpdateHoverAnim();
}

} // namespace NCreatureMode
