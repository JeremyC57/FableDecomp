// NEntityEvents::CEventKnockedOut::OnAdd(const CTCEntityEvents& events) -- when the knocker-out is a hero with hero stats, tell the stats about it (a CKnockedThingUnconscious modifier event carrying the victim's creature-def value) unless the victim is flagged or is a ghost sword
// Leaf: ?OnAdd@CEventKnockedOut@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z; 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811470, length 297 bytes (+ int3 padding), `ret 4`.
// Label correction: the catalog says CEventDied::OnAdd (byte twin 0x008115A0); this copy stores the
// NHeroStatModifierEvent::CKnockedThingUnconscious vtable 0x01272334, so it is ?OnAdd@CEventKnockedOut@NEntityEvents@@
// (Ego_r.pdb); no pointer to it survives in the exe (no vtable slot references it).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice), the interface map LowerBound @ 0x0040F020 and its const
// copy @ 0x004365B0, CGameDefinitionManager::Get @ 0x0044C6B0 (__fastcall), CDefinitionManager::GetDef<T> @ 0x0042AF3C,
// CDefClassBase::GetSubDef<CCreatureDef> @ 0x00485815 (landed; the catalog says CAbilityDef), CTCGhostSword::IsThingGhostSword(const CThing*) @ 0x007C53F0 (static __fastcall),
// CTCHeroStats::InformOfEvent(const NHeroStatModifierEvent::CBase&) @ 0x0057A56C, the defs' virtual slot 1 on release.
// Vtable: NHeroStatModifierEvent::CKnockedThingUnconscious 0x01272334 (RTTI) for the stack event.
// Layout: the event's knocked-out-by intelligent pointer +8 (GetPKnockedOutBy); CTCEntityEvents ParentThing +4; retail CThing interface bitset
// +0x20, interface map +0x44, def index (word) +0x8c; CCreatureDef PStats +0x40; component 0xa0's flag +0x10.
// Shape: the out-parameter GetInterface template; the def index goes through inline GetThing()/GetGlobalDefIndex()
// accessors (a direct member read loads the thing before the hero-stats component); the def pointers are CDefPointer locals released by their inline
// destructors at the end (null test, `dec [p+4] ; jne`, slot 1). Bodies of shared headers in sight: both
// interface-map LowerBound copies (0x0040F020 / const 0x004365B0), CDefinitionManager::GetDef<T> (0x0042AF3C) and
// CDefClassBase::GetSubDef<CCreatureDef> (0x00485815) -- VC7.1 then knows none of them keeps the
// address of the key or the def pointers, so the 4-key shares its frame word with the def pointer, the CCreatureDef
// pointer lives in the dead `events` slot and the 0xa0 key shares its word with the stack event.
#include "fable_compiler.h"
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // 0x0042AF3C
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
class CTCBase;
class CCreatureStatsDef;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x38];
    unsigned short m_globalDefIndex;                    // +0x8c
    long GetGlobalDefIndex() const { return m_globalDefIndex; }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


#define FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS
#include "engine/NHeroStatModifierEvent_CHitThing.h"
class CTCHeroStats { public:
    void InformOfEvent(const NHeroStatModifierEvent::CBase& event);   // 0x0057A56C (Ego_r.pdb, by reference)
};
struct CTCInterface_a0 {
    unsigned char _pad00[0x10];
    bool m_flag10;                                      // +0x10
};
class CTCGhostSword { public:
    static bool __fastcall IsThingGhostSword(const CThing* thing);   // 0x007C53F0 (Ego_r.pdb static)
};

class CTCEntityEvents { public:
    void* _vptr;
    CThing* ParentThing;                                // +0x04
    const CThing* GetThing() const { return ParentThing; }
};

#include "engine/NEntityEvents_CEventKnockedOut.h"

namespace NEntityEvents {
void CEventKnockedOut::OnAdd(const CTCEntityEvents& events)
{
    if (((CThing*)KnockedOutBy.GetPItem()) == 0)
        return;
    CTCHeroStats* stats;
    if (!((CThing*)KnockedOutBy.GetPItem())->GetInterface(&stats, 4))
        return;
    CDefPointer<const CThingBaseDef> def;
    CGameDefinitionManager::Get().GetDef(events.GetThing()->GetGlobalDefIndex(), &def);
    CDefPointer<const CCreatureDef> creatureDef;
    def->GetSubDef(&creatureDef);
    const CThing* thing = events.ParentThing;
    bool flagged = false;
    CTCInterface_a0* tc;
    if (thing->GetInterface(&tc, 0xa0) && tc->m_flag10)
        flagged = true;
    bool ghost = CTCGhostSword::IsThingGhostSword(thing);
    if (!flagged && !ghost) {
        NHeroStatModifierEvent::CKnockedThingUnconscious event(*creatureDef->PStats.Data);
        stats->InformOfEvent(event);
    }
}
}