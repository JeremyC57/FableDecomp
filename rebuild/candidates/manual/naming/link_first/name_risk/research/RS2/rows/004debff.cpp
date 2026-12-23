// Leaf: ?GetPBestCreatureForInteractionTypeWithinRangeLimit@CTCTargetingBase@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@MM@Z
// CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(long a0, long a1, long a2) -- constant 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEBFF, length 5 bytes (no padding: slot 32 follows at 0x004DEC04).
// Vtable 0x012419A4 (CTCTargetingSpirit, rtti-vtables.tsv) slot 31, shared by the vtables at 0x01242834 and 0x01271E9C.
// Part of the six-body catalogue row 004debf7 (skipped ledger, chunk 903).
// Shape: `xor eax,eax ; ret 0Ch`.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; class CThingCreatureBase; enum ECreatureInteractionType; enum ETCInterfaceType;
struct CTCTargetingBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual void BulletTimeFrameUpdate();
    virtual CThing *GetPBestThingForMeleeAttack() const;
    virtual CThingCreatureBase *GetPBestEnemyCreatureForAttack() const;
    virtual CThing *GetPBestThingForProjectileTargetingLock() const;
    virtual CThingCreatureBase *GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType, float, float) const;
    virtual CThingCreatureBase *GetPBestCreatureForInteractionType(ECreatureInteractionType) const;
    virtual CThing *GetPTargetedThing() const;
    virtual void SetPTargetedThing(CThing *);
    virtual CThing *GetPProjectileTargetedThing() const;
    virtual CThing *GetPTargetLockedThing() const;
    virtual bool GetTargetedPos(C3DVector &, float) const;
    virtual bool IsTargetedThingInRange(unsigned long) const;
protected:
    virtual void UpdateNearestInterestingThing();
public:              // vtable 0x012419A4
    
};
CThingCreatureBase * CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType a0, float a1, float a2) const
{
    return 0;
}
