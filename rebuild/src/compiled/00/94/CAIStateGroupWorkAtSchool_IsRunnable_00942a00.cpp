// CAIStateGroup_WorkAtSchool::IsRunnable() -- a villager kid with a school (and a village) works at school when the school building's sim-building def has Property bit 2 set and the school's own village says it is time to go to school
// Leaf: ?IsRunnable@CAIStateGroup_WorkAtSchool@@MAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00942A00, length 304 bytes (plain `ret`, virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the kid's +0x170 school pointer), CVectorMap::LowerBound
//          @ 0x004365B0 (const, the kid) / @ 0x0040F020 (the school) for the inlined interface-0x23 (CTCVillager) lookups,
//          GFGetPVillageInterface @ 0x007EE540 (x3), CThingBuilding::PeekPSimDefinition() const @ 0x0082D2D0 (Ego_r.pdb; CDefPointer by hidden
//          pointer, long-form inline release through the def's slot 1), GetPThingWorld @ 0x008FCFA0,
//          CTCVillage::IsTimeToGoToSchool(CThingAICreature*, CWorld*, bool) @ 0x0065A8EE.
// Model: the landed sibling CAIStateGroup_StayNearSchool::IsRunnable (0x009167F0) shared AI state-group model
//          (engine/CAIStateGroup_WorkAtSchool.h is a flattened 0x14-byte stub with no members used here).
// Shape: HasTC must be __forceinline -- with two lookups the plain inline member is emitted out of line for the school
//          test, and only the force-inlined form leaves ebx free for retail's shared 0x23 key register; the creature is
//          a named local read before the argument pushes; the bool rides in bl across the def release.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#include "fable_compiler.h"
class CTCBase;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound (this TU's copy) -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/C3DVector.h"
class CThing { public:
    const C3DVector& GetPos() const;            // 0x004C73D0 ?GetPos@CThing@@QBEABVC3DVector@@XZ (Ego_r.pdb)
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0xc];
    void* m_pSub60;                             // +0x60 (typed per use below)
    unsigned char _pad2[0x91 - 0x64];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    unsigned char m_flags92;                    // +0x92
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
    bool TestTC(long interfaceType) const       // std::bitset::test: `shr ; and cl,1` (kept as a byte when reused)
    {
        return ((m_presentBits[interfaceType >> 5] >> (interfaceType & 31)) & 1) != 0;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    // entry-returning lookup (the caller tests HasTC first and uses the entry's component directly)
    FABLE_FORCEINLINE const CInterfaceMap::value_type* FindEntryC(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        const CInterfaceMap::value_type* sel;
        if (it == map->end()) sel = map->end();
        else if (it->first <= interfaceType) sel = it;
        else sel = map->end();
        return sel;
    }
    FABLE_FORCEINLINE const CInterfaceMap::value_type* FindEntry(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        const CInterfaceMap::value_type* sel;
        if (it == map->end()) sel = map->end();
        else if (it->first <= interfaceType) sel = it;
        else sel = map->end();
        return sel;
    }
    // the bitset::test form: the test's bool is materialised (`shr ; and dl,1 ; mov [esp+x],dl`) and returned
    template<class T> FABLE_FORCEINLINE bool GetInterfaceT(T** ppOut, long interfaceType)
    {
        bool has = TestTC(interfaceType);
        if (has) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
        }
        return has;
    }
    // the ternary form (landed 0x00954690): the end/hit choice is ONE ternary, so the component lands straight in
    // the register of its use (ecx for a call on it); the miss path reads the never-written slot
    template<class T> FABLE_FORCEINLINE bool GetInterfaceX(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    // the KidCleanup form (landed 0x00915190): `if (mask) *pp = Lookup();` with an entry-value lookup
    FABLE_FORCEINLINE CTCBase* LookupValue(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap::value_type* p = m_interfaces.LowerBound(type);
        if (p == m_interfaces.end()) p = m_interfaces.end();
        else if (p->first > interfaceType) p = m_interfaces.end();
        return p->second;
    }
    template<class T> FABLE_FORCEINLINE void GetInterfaceK(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            *ppOut = (T*)LookupValue(interfaceType);
    }
    // GetInterface<T>() returning the component: hit = the entry's component, miss = the never-written local
    template<class T> FABLE_FORCEINLINE T* PeekInterface(long interfaceType)
    {
        T* component;
        if (HasTC(interfaceType))
            component = (T*)FindEntry(interfaceType)->second;
        return component;
    }
    // the out-parameter form whose result is ignored (no bool to keep: the component lands in its use register)
    template<class T> FABLE_FORCEINLINE void GetInterfaceV(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
        }
    }
};

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    void SetPItem(CThing* item);                // 0x00A01B90
};

struct CIntelligentPointerThing : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
    virtual void v00();
    CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { SetPItem(((CThing*)other.GetPItem())); return *this; }
};

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

long __fastcall GFGetCurrentFrame();            // 0x0049D870
unsigned long __fastcall GFROR13(unsigned long value);   // 0x00497890

class CAIStateGroupBase { public:
protected:
    const CWorld& PeekWorld() const;    // 0x008FCFA0
public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13();
    virtual long GetTimeToInitiate();           // slot 14 (+0x38)
    virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    unsigned long* GetPWorldSeed();             // 0x008FCFD0
    // the landed GetRandomObject random step: seed = ror13(seed*0x24A1 + 0x24DF), r = seed % range
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        unsigned long next = *seed * 0x24A1U + 0x24DFU;
        *seed = next;
        unsigned long rotated = GFROR13(next);
        *seed = rotated;
        return rotated % range;
    }
};

// vtable padding helpers: V4/V16 declare 4/16 placeholder virtual slots
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
class C2DVector { public:
    float x, y;
    float GetLengthSquared() const { return x * x + y * y; }
};
struct CRefCounted {                            // reference count base at +4 of a def
    long Count;
    void DecRef() { --Count; }
    long GetRefCount() const { return Count; }
};
class CSimBuildingDef { public:                        // the def the landed PeekPSimDefinition 0x0082D2D0 resolves
    virtual void v00();
    virtual void Destroy() const;               // slot 1 (+0x04)
    mutable CRefCounted Ref;                    // +0x04 (mutable: the PDB's CDefPointer<const CSimBuildingDef> releases a const def)
    unsigned char _pad08[0x3c - 0x08];
    unsigned long Property;                     // +0x3c (Ego_r.pdb CSimBuildingDef::Property +0x40; bit 2 tested here)
    FABLE_FORCEINLINE void ReleaseTemporary() const { Ref.DecRef(); if (Ref.GetRefCount() == 0) Destroy(); }
};
template <class T>
class CDefPointer { public:
    T* Object;
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) Object->ReleaseTemporary(); }
    T* operator->() const { return Object; }
};
class CThingBuilding : public CThing { public:
    CDefPointer<const CSimBuildingDef> PeekPSimDefinition() const;   // 0x0082D2D0 (Ego_r / FableWin spell the const instance; advisor kit t10)
};
struct CThingPos : CThing {
};
struct CTCVillager;
class CTCVillage;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)
struct CThingSchoolKid : CThing {
    unsigned char _pad94[0x170 - 0x94];
    CBaseIntelligentPointer PSchool;            // +0x170 CIntelligentPointer<CThingBuilding>
};
class CThingAICreature;
class CTCVillage { public:
    bool IsTimeToGoToSchool(CThingAICreature* creature, const CWorld& world, bool force);   // 0x0065A8EE
};
struct CAIStateGroup_WorkAtSchool : CAIStateGroupBase {
    CThingSchoolKid* GetCreature() const { return (CThingSchoolKid*)PBrain->PCreature; }
    protected:
    bool IsRunnable();
    public:
    virtual void Update();
};
bool CAIStateGroup_WorkAtSchool::IsRunnable()
{
    CThingBuilding* school = (CThingBuilding*)GetCreature()->PSchool.GetPItem();
    if (school && GetCreature()->HasTC(0x23)) {
        CTCVillager* villager = (CTCVillager*)GetCreature()->FindEntryC(0x23)->second;
        if (((CTCVillageMember*)villager)->GetPVillage()) {
            CDefPointer<const CSimBuildingDef> simDef = school->PeekPSimDefinition();
            if (simDef.Object) {
                if ((simDef->Property & 4) && school->HasTC(0x23)) {
                    CTCVillager* schoolVillager = (CTCVillager*)school->FindEntry(0x23)->second;
                    if (((CTCVillageMember*)schoolVillager)->GetPVillage()) {
                        CThingAICreature* creature = (CThingAICreature*)PBrain->PCreature;
                        bool result = ((CTCVillageMember*)schoolVillager)->GetPVillage()->IsTimeToGoToSchool(creature, PeekWorld(), false);
                        return result;
                    }
                }
            }
        }
    }
    return false;
}