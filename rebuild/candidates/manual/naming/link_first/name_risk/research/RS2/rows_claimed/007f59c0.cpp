// CTCTargetingBase::OnInitialActivate() -- resolve the owner def's sub-def into the component's def pointer
// Retail 0x007F59C0, 44 bytes (+4 int3). CTCTargetingBase vtable 0x012411FC slot 6 (16 of the CTC* slot-6
// entries are OnInitialActivate; the manifest label "CTCInventoryItem::OnCreate" is propagated).
// Shape: the owner thing's def pointer (CThing +0x70) is copied into a local CDefPointer (add-ref under
// a null test), CDefClassBase::GetSubDef<T> 0x007EA960 is called on it with the address of the
// component's def pointer (+0x30, `add ecx,30h ; push ecx`), and the copy is released with its own
// null test (`if (p && --p->refCount == 0) p->Destroy()`, the virtual destroy tail-jumped).
// engine headers: CTCTargetingBase's PDB layout only names members from +0x38 (the base is opaque), so
// the base members are modelled locally with descriptive names.

// Leaf: ?OnInitialActivate@CTCTargetingBase@@UAEXXZ

#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; class CThingCreatureBase; enum ECreatureInteractionType; enum ETCInterfaceType;
struct CSubDef;

class CDefClassBase { public:
    virtual void v00();
    virtual void Destroy();                        // slot 1
    long refCount;                                 // +0x04
    void AddRef() { ++refCount; }
    void Release() { if (--refCount == 0) Destroy(); }
    bool GetSubDef(CSubDef** out);                 // 0x007EA960 (GetSubDef<CAICreatureWillPowerIndicatorDef>)
};

struct CDefClassPointer {                          // CDefPointer<const CThingDef>
    CDefClassBase* Object;
    CDefClassPointer(const CDefClassPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }
    ~CDefClassPointer() { if (Object) Object->Release(); }
    CDefClassBase* operator->() const { return Object; }
};

class CThing { public:
    unsigned char _pad_00[0x70];
    CDefClassPointer PDef;                         // +0x70
};


class CTCTargetingBase : public CTCBase {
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
 public:
    unsigned char _pad_0c[0x24];
    CSubDef* PSubDef;                              // +0x30
    
};
void CTCTargetingBase::OnInitialActivate()
{
    CDefClassPointer def(ParentThing->PDef);
    def->GetSubDef(&PSubDef);
}
