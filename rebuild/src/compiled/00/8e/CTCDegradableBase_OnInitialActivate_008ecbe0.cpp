// CTCDegradableBase::OnInitialActivate() -- persist the parent when the def is degradable, re-evaluate a damaged parent's stage, and tell a switchable-navigation component whether the thing initially blocks navigation
// Leaf: ?OnInitialActivate@CTCDegradableBase@@MAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
//
// Retail 0x008ECBE0, 151 bytes (plain `ret`; vtable 0x0126A6A4 slot 6, Ego_r.pdb
// `?OnInitialActivate@CTCDegradableBase@@MAEXXZ`; the catalog "CTCDegradableBarrier::vfunc_6" is the
// slot name). Callees: CThing::SetThingScanInclusion(bool) @ 0x004C9C10, CTCDegradableBase::
// OnParentHealthChanged(bool) @ 0x008ECAC0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @
// 0x0040F020 (inlined GetInterface for interface 0x79, bit 25 of +0x2c), the switchable-navigation
// component's SetAsBlockingNavigation @ 0x00787580 (manifest "CTCSwitchableNavigation::InitialActivate"
// is a neighbour's name); the def's virtual slot 1 when the copied def pointer drops its last reference.
// Layout = Ego_r.pdb CTCDegradableBase (PDefinition +0x10, PParentThingPhysical +0x18); CDegradableDef
// Degradable +0x25, InitiallyBlocksNavigation +0x2c; retail CThingPhysical MaxHealth +0xb0 / Health
// +0xb4 (PDB +0xc8 / +0xcc: the containers before them are smaller in retail).
// Shape: the def comes from the inline by-value GetDefinition() (add-ref with a null test, release
// without one, Degradable parked in bl across the release); `Health < MaxHealth` gives `test ah,5 ; jp`;
// the navigation flag is read through the member pointer directly (no add-ref); a bool argument loaded from
// memory is pushed as `xor ecx,ecx ; mov cl` (a long parameter gives movzx); the component comes from the out-parameter GetInterface (`mov eax,[eax+4]` ... `mov ecx,eax`).
// Layout (supersedes any local-model note above): engine/CThingPhysical.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
// Naming (NF198, 2026-11-20, q11973): 0x004C9C10 is CThing::SetThingScanInclusion (Ego_r.pdb 0x004CB6B0 + FableWin.pdb 0x01CF8070
//   ?SetThingScanInclusion@CThing@@QAEX_N@Z; it sets IncludeInThingScans, bit 2 of +0x91, then calls UpdateThingScanInclusion): the local
//   CThing member was the stand-in SetAsGameStatePersisted_004c9c10 (respelled in place).
#include "fable_compiler.h"
#define CThingPhysical CThingPhysicalDonor
#include "engine/CThingPhysical.h"
#undef CThingPhysical
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned long HasInterface(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    void SetThingScanInclusion(bool include);              // 0x004C9C10
};

class CThingPhysical : public CThingPhysicalDonor {
 public:
};

class CDegradableDef { public:
    virtual void v00();
    virtual void DestroySelf();                             // slot 1 (+4)
    long          RefCount;                                 // +0x04
    unsigned char _pad08[0x25 - 0x08];
    bool          Degradable;                               // +0x25
    unsigned char _pad26[0x2c - 0x26];
    bool          InitiallyBlocksNavigation;                // +0x2c
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) DestroySelf(); }
};

template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object != 0) Object->AddRef(); }
    ~CDefPointer() { Object->Release(); }
    T* operator->() const { return Object; }
};

class CTCSwitchableNavigation { public:
    void SetAsBlockingNavigation(bool blocking);            // 0x00787580
};

class CTCDegradableBase { public:
    virtual void v00();
    CThing*                     ParentThing;                // +0x04 (CTCBase)
    bool                        ToBeRemoved;                // +0x08
    bool                        IsInGlobalUpdateTCs;        // +0x09
    long                        LastWorldFrameHit;          // +0x0c
    CDefPointer<CDegradableDef> PDefinition;                // +0x10 CDefPointer<const CDegradableDef>
    void*                       PCurrentDegradableInfo;     // +0x14
    CThingPhysical*             PParentThingPhysical;       // +0x18
    CDefPointer<CDegradableDef> GetDefinition() const { return PDefinition; }
    private:
    void OnParentHealthChanged(bool fromHit);
    public:
               // 0x008ECAC0
    protected:
    virtual void OnInitialActivate();
    public:
};

void CTCDegradableBase::OnInitialActivate()
{
    if (GetDefinition()->Degradable)
        ParentThing->SetThingScanInclusion(true);
    if (PParentThingPhysical->Health < PParentThingPhysical->MaxHealth)
        OnParentHealthChanged(true);
    CTCSwitchableNavigation* navigation;
    if (ParentThing->GetInterface(&navigation, 0x79))
        navigation->SetAsBlockingNavigation(PDefinition->InitiallyBlocksNavigation);
}