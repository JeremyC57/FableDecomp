// Leaf: ?Clone@CCreatureAction_UndeadRiseUp@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_UndeadRiseUp::Clone() -- new CCreatureAction_UndeadRiseUp(*this) with two levels of implicit copy constructor inlined: the CCombatActionBase copy out of line, the CCreatureAction_RiseUp vtable (0x01268C9C) and its byte at +0x114, then this class's vtable (0x01268F44) and its byte at +0x118
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DF80, length 80 bytes.
// Callees: operator new @ 0x00BFEA1A (0x11c bytes, null-checked), CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Shape: the landed Clone family (0x008C3D60); both class names come from rtti-vtables.tsv. RiseUp's byte is padded to +0x118 so UndeadRiseUp's byte
// follows it; sizeof = 0x11c.


#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_RiseUp.h"
class CCreatureActionBase;
class CCreatureAction_UndeadRiseUp : public CCreatureAction_RiseUp {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual void OnAnimationLoaded();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToEvadeAllHits() const;
protected:
    virtual bool WaitForMeshToLoad() const;
 public:   // vtable 0x01268F44; sizeof 0x11c
    unsigned char m_isSuspended;            // +0x118
    
};
CCreatureActionBase * CCreatureAction_UndeadRiseUp::Clone() const
{
    return new CCreatureAction_UndeadRiseUp(*this);
}
