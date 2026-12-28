// CTCHeroStats::SetMorality(long) -- clamps and applies a morality change, with tutorial, GUI, event, sound and morph updates
// Leaf: ?SetMorality@CTCHeroStats@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057C2E6, 523 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`, as the landed SetAge 0x0057B05F).
// Callees: CTCBase::GetDefinitionManager() @ 0x006869D0 (+0xDC the CHeroStatsDef; def +0xD0 / +0xD4 the adult / child
//          morality limits), std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x0040F020,
//          CTCHero::GiveTutorialForCategory(ETutorialCategory, bool) @ 0x006C9FA0, CPlayerGui::AddMoralityChange(long)
//          @ 0x00437930 ((&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790), CThingCreatureBase::IsChild() @ 0x00661F70, operator new @ 0x00BFEA1A,
//          CTCEntityEvents::AddEvent(NEntityEvents::CEventBase*) @ 0x008113C0, CTCHeroStats::CheckForNewExpressions() @ 0x0057BE71,
//          CCharString @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CThing::GetPos() @ 0x004C73D0,
//          CTCSoundPlayer::PlayUnattachedCriteria @ 0x0066BDF0, CTCHeroStats::GetMoralityPercentage() @ 0x0057A690,
//          CTCHeroMorph::SetMorality(float) @ 0x0071C000.
// Shape: the clamp is an inline by-reference limit over named bounds (min = -max; `v > hi` order); children re-clamp
// (written `change = Limit(); newMorality = change; change -= Morality;` for the direct edi load) against the
// child limit before the change is committed. The morality-changed event (vtable 0x0124F2DC) is built inline.
// Interfaces: 0x29 CTCHero (one-ternary pick: component straight into ecx), 0x42 CTCEntityEvents, 0x10 CTCSoundPlayer
// (`found = last; if (it != last && !(wanted < it->type)) found = it;`: retail keeps last in edi and overwrites it), 3 CTCHeroMorph.
// Layout: retail Morality +0x28 (PDB +0x30), MoralityChangingEnabled +0x2C (PDB +0x34).
// Name fix (agentNF6 2026-11-10): CThingCreatureBase::IsChild 0x00661F70 is const (?IsChild@CThingCreatureBase@@QBE_NXZ, Ego_r.pdb).
// Naming (NF198, 2026-11-20, q12049): the local CTCHeroStats::GetMoralityPercentage is const (Ego_r.pdb 0x0056DA5D + FableWin.pdb
//   ?GetMoralityPercentage@CTCHeroStats@@QBEMXZ; the self row 0x0057A690 defines it); respelled in place, was the non-const QAE form.
#include "fable_compiler.h"
#pragma optimize("s", on)

class CTCBase;
void* __cdecl operator new(unsigned int size);      // 0x00BFEA1A

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/C3DVector.h"

class CThing { public:
    unsigned char _pad_0x00[0x20];
    std::bitset<274> m_present;                         // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    const C3DVector& GetPos() const;            // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || wanted < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfacePick(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *out = (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceAlt(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            CInterfaceMap::value_type* found = map->end();
            if (it != map->end() && !(wanted < it->first))
                found = it;
            *out = (T*)found->second;
            return true;
        }
        return false;
    }
};

class CThingCreatureBase : public CThing { public:
    bool IsChild() const;                                  // 0x00661F70
};

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1); // 0x0099EBF0
    ~CCharString();                                  // 0x0099EAE0
};

// The morality-changed event (kit LF10_EVTBASE_1): the shared class model on the canonical NEntityEvents::CEventBase with its inline empty
//   destructor (was a local model with out-of-line virtual destructors, whose ??_G / ??_7 copies differed from the homes 0x0057F36F /
//   0x0124F2DC; GetType returned long). The implicit ??_GCEventMoralityChanged this unit emits is the home's size form.
// Fidelity: row device, not retail (kit LF2_CHARGING_1 precedent): the unit's frame-pointer pragmas are reset around the canonical
//   CEventBase so its ??_GCEventBase copy is the home 0x0057A502's form (no frame pointer; the header's own size region).
#pragma optimize("", on)
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#include "engine/NEntityEvents_CEventCreatureCharging.h"
// Fidelity: row device, not retail (kit LF2_CHARGING_1 precedent): the canonical header's region ends with optimize("", on), so the
//   unit restates its size pragma before the class header (VC7.1 compiles the implicit deleting destructor under the state at the class
//   definition; retail 0x0057F36F is the size form without a frame pointer), then its frame-pointer pragma for the leaf below.
#pragma optimize("s", on)
#include "engine/NEntityEvents_CEventMoralityChanged.h"

enum ETutorialCategory;   // MS forward enum (PDB parameter type)
class CTCHero { public:
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0
};
class CTCEntityEvents { public:
    void AddEvent(NEntityEvents::CEventBase* event);                // 0x008113C0
};
class CTCSoundPlayer { public:
    unsigned long PlayUnattachedCriteria(const CCharString& name, const C3DVector& pos, bool a, bool b);  // 0x0066BDF0
};
class CTCHeroMorph { public:
    void SetMorality(float morality);                // 0x0071C000
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void AddMoralityChange(long change);             // 0x00437930
};

class CHeroStatsDef { public:
    unsigned char _pad_0x00[0xD0];
    long          MaxMorality;                       // +0xD0
    long          MaxChildMorality;                  // +0xD4
};

class CGameDefinitionManager { public:
    unsigned char  _pad_0x00[0xDC];
    CHeroStatsDef* PHeroStatsDef;                    // +0xDC CDefPointer<const CHeroStatsDef>::Object
};

template <class T> inline const T& LimitRef(const T& v, const T& lo, const T& hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

class CTCBase
{
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

class CTCHeroStats : public CTCBase { public:
    void*         __vftable;                         // +0x00
    CThing*       ParentThing;                       // +0x04 CTCBase
    unsigned char _pad_0x08[0x20];
    long          Morality;                          // +0x28 (PDB +0x30)
    bool          MoralityChangingEnabled;           // +0x2C (PDB +0x34)

    const CHeroStatsDef* GetHeroStatsDef() const { return GetDefinitionManager().PHeroStatsDef; }
    void CheckForNewExpressions();                   // 0x0057BE71
    float GetMoralityPercentage() const;             // 0x0057A690
    void SetMorality(long morality);
};

void CTCHeroStats::SetMorality(long morality)
{
    if (!MoralityChangingEnabled)
        return;
    long maxMorality = GetHeroStatsDef()->MaxMorality;
    long minMorality = -maxMorality;
    long newMorality = LimitRef(morality, minMorality, maxMorality);
    long change = newMorality - Morality;
    if (change != 0) {
        CTCHero* hero;
        if (ParentThing->GetInterfacePick(&hero, 0x29) && hero)
            hero->GiveTutorialForCategory((ETutorialCategory)0x19, false);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().AddMoralityChange(change);
        if (((CThingCreatureBase*)ParentThing)->IsChild()) {
            long maxChild = GetHeroStatsDef()->MaxChildMorality;
            long minChild = -maxChild;
            change = LimitRef(morality, minChild, maxChild);
            newMorality = change;
            change -= Morality;
        }
        if (change != 0) {
            CTCEntityEvents* events;
            if (ParentThing->GetInterface(&events, 0x42))
                events->AddEvent(new NEntityEvents::CEventMoralityChanged(change));
            Morality = newMorality;
            CheckForNewExpressions();
            CTCSoundPlayer* sound;
            if (ParentThing->GetInterfaceAlt(&sound, 0x10))
                sound->PlayUnattachedCriteria("MORALITY_CHANGE", ParentThing->GetPos(), true, false);
        }
    }
    CTCHeroMorph* morph;
    if (ParentThing->GetInterface(&morph, 3))
        morph->SetMorality(GetMoralityPercentage());
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
