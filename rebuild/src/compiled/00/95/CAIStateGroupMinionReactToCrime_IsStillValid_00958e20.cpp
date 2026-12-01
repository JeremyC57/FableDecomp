// Leaf: ?IsStillValid@CAIStateGroup_MinionReactToCrime@@UBE_NXZ
// CAIStateGroup_MinionReactToCrime::IsStillValid() -- still valid while the villager's most recent "run and find a
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// guard" crime deed exists, a guard is on the level, and the village has not yet dealt with that crime.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00958E20, length 216 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x004365B0 (two inlined lookups: type 0x23 = CTCVillager, bit 3 of the dword at
// +0x24; type 0x4F = CTCCreatureOpinionOfHero, bit 15 of the dword at +0x28 -> `test ch,ch ; jns`),
// GFGetPVillageInterface @ 0x007EE540, CTCCreatureOpinionOfHero::FindMostRecentDeed<COpinionDeedFilter_
// IsCrimeToRunAndFindAGuard> @ 0x006610C7 (empty filter, out handle preset to -1, true), IsGuardOnLevel @ 0x00958C00,
// the village's crime query @ 0x0065914B (manifest "CBankFileAsyncData::StartRead" is propagated and wrong).
// Shape: the deed's handle is `deed->type == 0x35 ? deed->+0x24 : handle` (the out handle shares the key word).
// Engine header names for the state group; the header flattens the base, so the class is modelled locally.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// GetInterface: the inline out-parameter lookup picks the entry with the end/hit ternary (`*out = (it == last || k <
//   it->type ? last : it)->component`), which loads the component straight into the register retail uses.
// NF563 (2026-12-01, F561-8 unit for 0x006610C7): the row-local CTCCreatureOpinionOfHero model is engine/CTCCreatureOpinionOfHero.h
//   (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO + _FINDMOSTRECENTDEED_FILTER with its prelude FABLE_RETAIL_DEF_CLASS_BASE, as the landed 0x0065BFFA;
//   NF561-2): the call to 0x006610C7 now binds its self, the PDB template const member
//   ??@VCOpinionDeedFilter_IsCrimeToRunAndFindAGuard@@@CTCCreatureOpinionOfHero@@QBEPBVCOpinionDeed@@ABV..@PAJ_N@Z (Ego_r + FableWin);
//   was the untabled non-template ?FindMostRecentDeed@CTCCreatureOpinionOfHero@@QAEPAV..@Z. Leaf unchanged.
#include "fable_compiler.h"
class CTCBase;
class CThing;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x004365B0.
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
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
    // entry-returning lookup (the caller tests HasTC first and uses the entry's component directly)
    FABLE_FORCEINLINE const CInterfaceMap::value_type* FindEntry(long interfaceType)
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
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual bool IsStillValid();                // slot 5  (+0x14)
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void InitStateGroup();              // slot 13 (+0x34)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

struct CBaseIntelligentPointerCtor {            // CBaseIntelligentPointer (8 bytes: vptr + item)
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointerCtor();              // 0x00A01B10
    CThing* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CThing* item);                // 0x00A01B90
    ~CBaseIntelligentPointerCtor();             // 0x00A01C10
};

// `PThing = thing` is the converting-temporary + inline `SetPItem(other.GetPItem())` assignment.
struct CIntelligentPointerThing : CBaseIntelligentPointerCtor {
    FABLE_FORCEINLINE CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointerCtor() { SetPItem(item); }
    FABLE_FORCEINLINE CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { SetPItem(other.GetPItem()); return *this; }
};

class COpinionDeedFilter_IsCrimeToRunAndFindAGuard { public: };
class COpinionDeed { public:
    long Type;                                  // +0x00
    unsigned char _pad[0x20];
    long CrimeHandle;                           // +0x24
};
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_FINDMOSTRECENTDEED_FILTER
#include "engine/CTCCreatureOpinionOfHero.h"   // the filter-only FindMostRecentDeed template (0x006610C7), as 0x0065BFFA

struct CTCVillager;
class CTCVillage { public:
public:
    bool HasCrimeBeenReported(long);   // 0x0065914B
};
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

struct CAIStateGroup_MinionReactToCrime : CAIStateGroupBase {
    long OpinionDeedHandle;                     // +0x14
    bool GuardTold;                             // +0x18
    bool AllowDuplicateReactToCrime;            // +0x19
    bool DeedMaskApplied;                       // +0x1a
private:
    bool IsGuardOnLevel() const;                // 0x00958C00 ?IsGuardOnLevel@CAIStateGroup_MinionReactToCrime@@ABE_NXZ (both PDBs)
public:
    virtual bool IsStillValid() const;
};

bool CAIStateGroup_MinionReactToCrime::IsStillValid() const
{
    if (PBrain->PCreature->HasTC(0x23)) {
        CTCVillage* village = ((CTCVillageMember*)((CTCVillager*)PBrain->PCreature->FindEntry(0x23)->second))->GetPVillage();
        CTCCreatureOpinionOfHero* opinion;
        if (village != 0 && PBrain->PCreature->GetInterface(&opinion, 0x4f)) {
            COpinionDeedFilter_IsCrimeToRunAndFindAGuard filter;
            long handle = -1;
            const COpinionDeed* deed = opinion->FindMostRecentDeed(filter, &handle, true);
            if (deed != 0) {
                long crime;
                if (deed->Type == 0x35)
                    crime = deed->CrimeHandle;
                else
                    crime = handle;
                if (IsGuardOnLevel() && !village->HasCrimeBeenReported(crime))
                    return true;
            }
        }
    }
    return false;
}