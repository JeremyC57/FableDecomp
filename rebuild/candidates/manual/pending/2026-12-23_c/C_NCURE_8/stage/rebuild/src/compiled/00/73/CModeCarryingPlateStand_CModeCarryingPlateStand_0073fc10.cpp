// NCreatureMode::CModeCarryingPlateStand::CModeCarryingPlateStand(CThing& thing) -- the (inline) CModeCarryingStandBase base constructor, i.e. CModeStandBase(thing),
//   this mode's vtable, then the CAnimFilterOfGroup member Filter (+0x68) built from "CARRYING_PLATE" through an implicit CCharString temporary
// Leaf: ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FC10, 116 bytes, thiscall, `ret 4`; the same bytes as the landed CModeCarryingGoodsStand ctor 0x0073FCE0
//   (BEH u1) but for the string 0x01267AD4 and the vtable 0x01267AA0. No CModeCarryingStandBase vtable store and no call: its constructor is inline.
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public, CThing&); the vtable is RTTI
//   .?AVCModeCarryingPlateStand@NCreatureMode@@ (direct base NCreatureMode::CModeCarryingStandBase@0); its caller is NCreatureMode::CModeCarryingPlateStand::Alloc 0x007426F0.
// Respell (agent BEH2, modeunits2 run): was ??0CModeCarryingPlateStand@@QAE@PAVCThing@@@Z (global namespace, CThing*) on row-local models; now on the shared
//   engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h (inline ctor), as 0x0073FCE0.
// CModeCarryingStandBase (inline constructor, three CModeBase overrides, the pure GetHoldingAnimIndex in slot 12) comes from the shared
//   engine/NCreatureMode_CModeCarryingWeaponStand.h; the override here is FableWin ?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ 0x008D6540.
// Port (agent BEH67, run uPC; RN66-5): moved from the NO_CONTAINERS flat view onto the typed CModeBase / CModeStandBase view (the 0x0073FCE0 macro set), so the
//   ??_7CModeCarryingPlateStand@NCreatureMode@@6B@ copy this TU emits names retail's slots (the flat view put GetAnimFilter at slot 2, where retail has
//   CModeStandBase::AnimUpdate 0x00862EC0: vtgate2 BAD, beh8_b1 ruling 9). Bytes unchanged.
// Members: Ego_r.pdb CModeCarryingPlateStand Filter +0x68. Virtuals declared as the landed sibling rows spell them: GetType 0x0073FC90, GetAnimFilter 0x0073FCA0.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27    // the deleting destructor of CAnimFilterBase 0x0041CCE4 is a size copy in Fable.exe
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeCarryingWeaponStand.h"
namespace NCreatureMode {
class CModeCarryingPlateStand : public CModeCarryingStandBase {
public:
    CModeCarryingPlateStand(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x0073FC90
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x0073FCA0
protected:
    virtual long GetHoldingAnimIndex() const;                            // slot 12, 0x008D6540
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
CModeCarryingPlateStand::CModeCarryingPlateStand(CThing& thing)
    : CModeCarryingStandBase(thing), Filter("CARRYING_PLATE")
{
}
}
