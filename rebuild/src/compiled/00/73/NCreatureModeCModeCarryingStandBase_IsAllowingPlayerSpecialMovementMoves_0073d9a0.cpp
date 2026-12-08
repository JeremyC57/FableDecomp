// NCreatureMode::CModeCarryingStandBase::IsAllowingPlayerSpecialMovementMoves() const -- the carrying modes allow no special movement moves: returns false
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073D9A0, 3 bytes (`xor al,al ; ret`), thiscall; vftable 0x01267AA0 (CModeCarryingPlateStand) slot 9, the CModeBase slot
//   IsAllowingPlayerSpecialMovementMoves (engine/CTCCreatureModeManager.h FABLE_RETAIL_CMODEBASE_VIRTUALS).
// Identity (agent BEH67, run uPC; PRIORITY beh67): FableWin.pdb ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ (0x024B90E0; one
//   PDB name set, used as proven, owner 2026-11-30): public virtual const, overriding CModeBase's slot 9. Was ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@@QAE_NXZ
//   (global namespace, non-virtual, non-const, on a row-local empty struct).
// Model (R522-7: making it virtual is a port): the typed CModeBase / CModeStandBase view (the 0x0073FCE0 macro set); CModeCarryingStandBase has no engine header, so it is
//   declared here as 0x0073FC10 declares it (FableWin ??0CModeCarryingStandBase@NCreatureMode@@QAE@AAVCThing@@@Z inline, Ego_r sizeof 0x68 = CModeStandBase's, no own
//   members) with its three CModeBase overrides (FableWin / Ego_r spellings; retail 0x01267AA0 slots 3 / 6 / 9) and its protected pure
//   GetHoldingAnimIndex (slot 12, _purecall in 0x01267400; the override is FableWin ?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ 0x008D6540). No vtable is emitted here (no constructor is used).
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
namespace NCreatureMode {
class CModeCarryingStandBase : public CModeStandBase {
public:
    CModeCarryingStandBase(CThing& thing) : CModeStandBase(thing) { }
    virtual void FrameUpdate();                                          // slot 3, 0x008D88A0
    virtual void OnDeactivate();                                         // slot 6, 0x008D8960
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9
protected:
    virtual long GetHoldingAnimIndex() const = 0;                        // slot 12 (_purecall in 0x01267400)
};
bool CModeCarryingStandBase::IsAllowingPlayerSpecialMovementMoves() const
{
    return false;
}
}
