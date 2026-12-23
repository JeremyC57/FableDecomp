// CTCTargetingPlayer::IsTargetedThingOfTypeInRange(unsigned long typeMask) -- the targeted thing must carry one of the targeting flags; unless the type is 2 the world's free-targeting switch accepts it outright, otherwise it must lie within the targeting range the owner's targeting def gives for that type and the weapon in its primary slot
// Leaf: ?IsTargetedThingInRange@CTCTargetingPlayer@@UBE_NK@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008039A0, 371 bytes (`ret 4`); CTCTargetingPlayer vtable 0x0124280C slot 38
//          (catalog "vfunc_38"; the name used here is descriptive, the source keeps the catalog leaf).
// Callees: virtual GetPTargetedThing (slot 33, +0x84; three calls); CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const
//          0x004365B0 (CTCTargeted 9, CTCCarrying 0x46); CTCBase::PeekWorld() const 0x00686A80; CWorld accessor 0x0049D9D0 (its
//          bool +0x20a; names descriptive); CDefClassBase::GetSubDef<CTargetingDef> 0x007EA960 (manifest twin label
//          "<CAICreatureWillPowerIndicatorDef>"); CTCCarrying::GetThingInPrimarySlot 0x006A1440;
//          GetTargetingRangeForTargetType(unsigned long, const CTargetingDef*, CThing*, CThing*) 0x008028D0 (__fastcall);
//          CThing::GetPos 0x004C73D0 (x2); the def's slot 1 (destroy).
// Layout: CTCTargeted::TargetingFlags +0x0c (engine/CTCTargeted.h, as the landed IsTargetedThingOfType 0x007F5A70); retail
//          CThing interface bitset +0x20, map +0x44, the def class +0x70 (descriptive).
// Shape: both interface lookups are the out-pointer GetInterface without a test, its entry pick a ternary (component lands in ecx); the
//          squared distance is summed Z, X, Y; the def pointer's dtor releases with `dec [ebp+4]`.
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
class C3DVector; class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; class CThing; class CThingCreatureBase; enum ECreatureInteractionType; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTargetingDef { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long m_count;                               // +0x04
    void Release() { if (--m_count == 0) Destroy(); }
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer() { if (Object) Object->Release(); }
};
class CDefinitionManager { public:
    CTargetingDef* PeekDefFromGlobalIndex(long index);  // stand-in only
};
class CDefClassBase { public:
    virtual long* GetSubDefIndex(const char* name);    // stand-in only (retail: slot 14, CCharString name)
    unsigned char       _pad_0x04[0x18];
    CDefinitionManager* m_pManager;             // +0x1c
    bool GetSubDef(CDefPointer<CTargetingDef>* out);   // 0x007EA960 (GetSubDef<CTargetingDef>)
};
// Stand-in for the GetSubDef<CTargetingDef> template body (0x007EA960, not graded here), as in the landed GetTotalWinnings
// 0x005EA310: compiled above the caller without inlining so VC7.1 sees what it writes.
#pragma auto_inline(off)
bool CDefClassBase::GetSubDef(CDefPointer<CTargetingDef>* out)
{
    long* index = GetSubDefIndex("CTargetingDef");
    if (index == 0)
        return false;
    CTargetingDef* def = m_pManager->PeekDefFromGlobalIndex(*index);
    if (out->Object != def) {
        if (out->Object)
            out->Object->Release();
        out->Object = def;
        if (def)
            ++def->m_count;
    }
    return true;
}
#pragma auto_inline(on)
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x1c];
    CDefClassBase* PDef;                        // +0x70
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)(it == map->end() || interfaceType < it->first ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    const C3DVector& GetPos() const;       // 0x004C73D0
};
class CTCTargeted { public:
    unsigned char _pad00[0x0c];
    unsigned long TargetingFlags;               // +0x0c
};
class CTCCarrying { public:
public:
    CThing* GetThingInPrimarySlot() const;   // 0x006A1440
};
float __fastcall GetTargetingRangeForTargetType(unsigned long type, const CTargetingDef* def, CThing* owner, CThing* weapon);   // 0x008028D0
class CPlayer { public:                          // descriptive
    unsigned char _pad00[0x20a];
    bool FreeTargeting;                         // +0x20a
};
class CWorld { public:
public:
    const CPlayer* PeekMyPlayer() const;   // 0x0049D9D0
};
class CTCBase
{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void Copy(const CTCBase &);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString &) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase &);

public:
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};
class CTCTargetingBase : public CTCBase
{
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
};

class CTCTargetingPlayer : public CTCTargetingBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual CThing *GetPTargetedThing() const;
    virtual void SetPTargetedThing(CThing *);
    virtual bool GetTargetedPos(C3DVector &, float) const;
    virtual CThing *GetPBestThingForMeleeAttack() const;
    virtual CThing *GetPBestThingForProjectileTargetingLock() const;
    virtual CThing *GetPProjectileTargetedThing() const;
    virtual CThing *GetPTargetLockedThing() const;
    virtual bool IsTargetedThingInRange(unsigned long) const;
protected:
    virtual void UpdateNearestInterestingThing();
 public:
    CThing* ParentThing;                        // +0x04 (CTCBase)
    
};
bool CTCTargetingPlayer::IsTargetedThingInRange(unsigned long typeMask) const
{
    if (!GetPTargetedThing())
        return false;
    const CTCTargeted* targeted;
    GetPTargetedThing()->GetInterface(&targeted, 9);
    if (!(targeted->TargetingFlags & typeMask))
        return false;
    if (typeMask != 2 && PeekWorld().PeekMyPlayer()->FreeTargeting)
        return true;
    CTCCarrying* carrying;
    CDefPointer<CTargetingDef> def;
    ParentThing->PDef->GetSubDef(&def);
    ParentThing->GetInterface(&carrying, 0x46);
    float range = GetTargetingRangeForTargetType(typeMask, def.Object, ParentThing, carrying->GetThingInPrimarySlot());
    CThing* owner = ParentThing;
    const C3DVector& targetPos = GetPTargetedThing()->GetPos();
    const C3DVector& ownerPos = owner->GetPos();
    C3DVector offset(ownerPos.X - targetPos.X, ownerPos.Y - targetPos.Y, ownerPos.Z - targetPos.Z);
    bool inRange = offset.Y * offset.Y + offset.X * offset.X + offset.Z * offset.Z <= range * range;
    return inRange;
}
