// NCreatureMode::CModeCarryingPlateStand::CModeCarryingPlateStand(CThing& thing) -- the (inline) CModeCarryingStandBase base constructor, i.e. CModeStandBase(thing),
//   this mode's vtable, then the CAnimFilterOfGroup member Filter (+0x68) built from "CARRYING_PLATE" through an implicit CCharString temporary
// Leaf: ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FC10, 116 bytes, thiscall, `ret 4`; the same bytes as the landed CModeCarryingGoodsStand ctor 0x0073FCE0
//   (BEH u1) but for the string 0x01267AD4 and the vtable 0x01267AA0. No CModeCarryingStandBase vtable store and no call: its constructor is inline.
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public, CThing&); the vtable is RTTI
//   .?AVCModeCarryingPlateStand@NCreatureMode@@ (direct base NCreatureMode::CModeCarryingStandBase@0); its caller is NCreatureMode::CModeCarryingPlateStand::Alloc 0x007426F0.
// Respell (agent BEH2, modeunits2 run): was ??0CModeCarryingPlateStand@@QAE@PAVCThing@@@Z (global namespace, CThing*) on row-local models; now on the shared
//   engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h (inline ctor), as 0x0073FCE0.
// CModeCarryingStandBase: no engine header models it, so it is declared here (FableWin.pdb ??0CModeCarryingStandBase@NCreatureMode@@QAE@AAVCThing@@@Z, one PDB:
//   Ego_r.pdb has no out-of-line copy, Fable.exe neither; Ego_r.pdb sizeof 0x68 = CModeStandBase's, no own members) with its inline constructor.
//   Its virtual overrides (FrameUpdate, OnDeactivate, IsAllowingPlayerSpecialMovementMoves) are not needed here and are not declared.
// Members: Ego_r.pdb CModeCarryingPlateStand Filter +0x68. Virtuals declared as the landed sibling rows spell them: GetType 0x0073FC90, GetAnimFilter 0x0073FCA0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeCarryingStandBase : public CModeStandBase {
public:
    CModeCarryingStandBase(CThing& thing) : CModeStandBase(thing) { }
};
class CModeCarryingPlateStand : public CModeCarryingStandBase {
public:
    CModeCarryingPlateStand(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x0073FC90
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x0073FCA0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
CModeCarryingPlateStand::CModeCarryingPlateStand(CThing& thing)
    : CModeCarryingStandBase(thing), Filter("CARRYING_PLATE")
{
}
}
