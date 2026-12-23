// Leaf: ?OnInitialActivate@CTCCrateStack@@UAEXXZ
// CTCCrateStack::vfunc_6() -- initial activation: unless the game subsystem says otherwise, take the crate def index from the owning village's def; a stack with no village or no crate def kills its thing
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
//
// Retail 0x007B6A80, 137 bytes (plain `ret`). Vtable 0x0126DA14 (CTCCrateStack) slot 6.
// Callees: the CTCBase accessor @ 0x00686D60 (`[0x013B8A1C]+0x1c`, unidentified subsystem; its virtual
// slot 9 returns a bool -- landed CTCAmbientBird::OnInitialActivate 0x007E1F70 model),
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0, CTCVillageMember::GetPVillage
// @ 0x007EE540 (manifest "IS_THING_ALIVE<..>" propagated), the village def's virtual slot 1 (release
// at zero), CThing::Kill(bool) @ 0x004C9B80.
// Layout = Ego_r.pdb CTCCrateStack: CrateDefIndex +0x1c. The village's def pointer is at +0x94 in
// retail (the PDB's PDef_Object is +0x120 behind its wider containers), the def's crate index at +0x40.
// Shape: the out-parameter GetInterface (interface 0x23, `test byte [eax+24h],8`) with an
// uninitialised out pointer (stale `mov eax,[esp+4]`); `CDefPointer<const CVillageDef> def =
// village->PDef;` is a local copy (null-tested add-ref) whose destructor releases WITHOUT a null test
// (`dec [ecx+4] ; jne`); CrateDefIndex is re-read for the test; one shared Kill(false).
#include "fable_compiler.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                             // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    void Kill(bool removeNow);                              // 0x004C9B80
};

class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                                 // slot 1
    long m_refCount;                                        // +4
};

class CVillageDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x40 - 0x08];
    long          CrateDefIndex;                            // +0x40
};

template <class T>
class CDefPointer { public:
    T* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object)
    {
        if (Object)
            ++Object->m_refCount;
    }
    ~CDefPointer()
    {
        if (--Object->m_refCount == 0)
            Object->Destroy();
    }
    T* operator->() const { return Object; }
};

class CTCVillage { public:
    unsigned char           _pad00[0x94];
    CDefPointer<CVillageDef> PDef;                          // +0x94 CDefPointer<const CVillageDef>
};

class CTCVillageMember { public:
public:
    CTCVillage* GetPVillage() const;   // 0x007EE540
};

class CMainGameComponent { public:                                     // partial view: CTCBase::PeekComponent() 0x00686D60 ([0x013B8A1C]+0x1c)
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool IsEditorActive() const;                            // slot 9 (+0x24) 0x004197B0 FableWin.pdb ?IsEditorActive@CMainGameComponent@@UBE_NXZ (was IsSuppressed)
};

class CTCBase {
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
 public:                                 // row-local view of the component base (Ego_r.pdb CTCBase: vptr, ParentThing)
    CThing*       ParentThing;                              // +0x04 (CTCBase)
protected:
    const CMainGameComponent& PeekComponent() const;   // 0x00686D60 Ego_r.pdb ?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ
};
class CTCCrateStack : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
 public:
    unsigned char _pad08[0x1c - 0x08];                      // +0x08 CTCBase, FirstCrate, SecondCrate
    long          CrateDefIndex;                            // +0x1c
    
};
void CTCCrateStack::OnInitialActivate()
{
    if (!PeekComponent().IsEditorActive())
    {
        CTCVillageMember* member;
        ParentThing->GetInterface(&member, 0x23);           // TC_VILLAGE_MEMBER
        CTCVillage* village = member->GetPVillage();
        if (village)
        {
            {
                CDefPointer<CVillageDef> def = village->PDef;
                CrateDefIndex = def->CrateDefIndex;
            }
            if (CrateDefIndex != 0)
                return;
        }
        ParentThing->Kill(false);
    }
}
