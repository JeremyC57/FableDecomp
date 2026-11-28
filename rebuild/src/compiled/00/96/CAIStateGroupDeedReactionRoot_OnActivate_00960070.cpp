// CAIStateGroup_DeedReactionRoot::OnActivate() -- terminate unless the thing reacted to lives; reset the delivered flags, then either remember a virtual deed's source UID or apply the creature's pending deed log
// NF167 (2026-11-20, q5043): callee 0x00683B00 respelt from the row-local stand-in CTCHeroOpinionDeedLog::ApplyPendingDeedLog (no PDB
//   member) to ?ClearPendingDeeds@CTCCreatureOpinionOfHero@@QAEXXZ (Ego_r 0x00591750 / FableWin 0x01F47AF0; the landed self row) on the
//   shared engine/CTCCreatureOpinionOfHero.h (NF167 opt-in FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_CLEARPENDINGDEEDS): interface 0x4F is
//   TCI_CREATURE_OPINION_OF_HERO (engine/ETCInterfaceType.h; the class's GetInterfaceType 0x00686680 is `mov eax,4Fh`).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00960070, length 163 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (IS_THING_ALIVE inlined, then the thing),
// CAIStateGroupBase::Terminate @ 0x008FCF40 (sets Terminated +0x10; manifest "CXMVPlaybackInfo" ctor label is a byte twin),
// CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (type 0x4F = word 2 bit 15, `test ch,ch ; jns`),
// CTCHeroOpinionDeedLog::ApplyPendingDeedLog @ 0x00683B00.
// Shape: the deed-log component is deliberately unset when the interface is absent (retail calls through the dead key
// slot), so `T* tc; if (HasTC(k)) tc = GetTC(k); tc->Apply();` -- VC duplicates the call tail per arm here.
// `DeliveredReaction = DeliveredSpeech = false` shares the `xor al,al` with the DeedIsVirtual compare.
// Layout: Ego_r.pdb CAIStateGroup_DeedReactionRoot = retail (ThingReactingTo +0x14, DeedIsVirtual +0x24,
// LastThingOpinionSourceUID +0x28 (CThing::UniqueID +0x18, ulong64), DeliveredReaction +0x34, DeliveredSpeech +0x35).
#include "fable_compiler.h"
class CThing;

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};

template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer() { }
    CIntelligentPointer(T* item) { SetPItem((CThing*)item); }
    T* Get() const { return (T*)GetPItem(); }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};

class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing
{ public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    unsigned char _pad_0x54[0x3d];
    unsigned char m_flags91;                        // +0x91 bit 0: dead

    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CInterfaceMap::value_type* FindEntry(long type)    // the entry; `->component` read at the call site
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        CInterfaceMap::value_type* end = map->end();
        CInterfaceMap::value_type* sel;
        if (it == end)
            sel = end;
        else if (it->first <= type)
            sel = it;
        else
            sel = end;
        return sel;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(long type, T** out)
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
        {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CAIBrain
{ public:
    unsigned char _pad0[0x18];
    CThing* Creature;                               // +0x18
};

struct CThingWithUID                                // CThing::UniqueID at +0x18
{
    unsigned char _pad00[0x18];
    unsigned __int64 UniqueID;                      // +0x18
};

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_CLEARPENDINGDEEDS
#include "engine/CTCCreatureOpinionOfHero.h"   // ClearPendingDeeds 0x00683B00 (NF167 opt-in)

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CAIStateGroupBase (its engine header under the landed define
// block below, copied from the landed includer 00/8f/CAIStateGroupChickenWander_CAIStateGroupChickenWander_008fd732.cpp), replacing this row's stand-in `CAIStateGroupBase`; CAIStateGroup_DeedReactionRoot stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"

struct CAIStateGroup_DeedReactionRoot : CAIStateGroupBase {
    CIntelligentPointer<const CThing> ThingReactingTo;   // +0x14
    long CurrentDeedType;                           // +0x1c
    long CurrentDeedHandle;                         // +0x20
    bool DeedIsVirtual;                             // +0x24
    unsigned __int64 LastThingOpinionSourceUID;     // +0x28
    long LastOpinionSourceVirtualDeedID;            // +0x30
    bool DeliveredReaction;                         // +0x34
    bool DeliveredSpeech;                           // +0x35
    void OnActivate();
};

FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<const CThing>& p)
{
    if (p.GetPItem() != 0)
    {
        if (!(p.GetPItem()->m_flags91 & 1))
            return true;
    }
    return false;
}

void CAIStateGroup_DeedReactionRoot::OnActivate()
{
    if (!IS_THING_ALIVE(ThingReactingTo))
    {
        Terminate();
        return;
    }
    DeliveredReaction = false;
    DeliveredSpeech = false;
    if (DeedIsVirtual)
    {
        LastThingOpinionSourceUID = ((CThingWithUID*)ThingReactingTo.GetPItem())->UniqueID;
        return;
    }
    CThing* creature = PBrain->Creature;
    CTCCreatureOpinionOfHero* opinion;
    if (creature->HasTC(0x4f))
        opinion = (CTCCreatureOpinionOfHero*)creature->FindEntry(0x4f)->second;
    opinion->ClearPendingDeeds();
}