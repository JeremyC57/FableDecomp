// CTCHeroOpinionDeedLog::IsDeedWitnessed(long, bool) -- true when any live creature with an opinion-of-hero component knows of the deed
// Leaf: ?IsDeedWitnessed@CTCHeroOpinionDeedLog@@QAE_NJ_N@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C5E90, 227 bytes (+ int3 padding), `ret 8`.
// Callees: malloc @ 0x00BFEA0E (the list header node), free @ 0x00BFEA14 (the inlined list destructor),
//          CTCBase::GetThingSearchTools() const @ 0x00686D90, CThingSearchTools::
//          GetAllThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_HasTC>(filter, list)
//          @ 0x004ACF90 (manifest names a vector instantiation of the same template), CVectorMap<ETCInterfaceType,
//          CTCBase*>::LowerBound @ 0x0040F020, CTCCreatureOpinionOfHero::KnowsOfDeed(long, bool) @ 0x00683650, the
//          out-of-line list destructor @ 0x004AB4F0 (label "CGuiControlTreePane::SortTreeRecursively" is propagated).
// Shape: a local list<CThingAICreature*> (self-linked 12-byte header) is filled with every thing passing a 4-byte HasTC(0x4F)
// filter (CThingFilter_None is an empty base); each live entry (IS_THING_ALIVE inlined) with the opinion component
// (masked HasTC word, `test ch,ch ; jns`) is asked KnowsOfDeed (the GetTC key homed in the dead `deed` slot, the
// deed held in ebx, the component loaded straight into ecx by the one-ternary GetTC). The list header pointer
// stays in edi across GetAllThings because that template's body is compiled earlier in the TU. The list's in-class destructor is inlined on the shared `return false` path and called out of
// line on the early `return true` (VC7.1 inlines an in-class inline member at its first call only).
// Layout: CThing interface bitset +0x20, map +0x44, dead flag +0x91 bit 0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_ISDEEDWITNESSED
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/ThingAlive.h"

class CTCCreatureOpinionOfHero : public CTCBase {          // interface type 0x4F
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CREATURE_OPINION_OF_HERO; }
    bool KnowsOfDeed(long handle, bool flag);              // 0x00683650
};

bool CTCHeroOpinionDeedLog::IsDeedWitnessed(long handle, bool flag)
{
    std::list<CThingAICreature*> creatures;
    PeekThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_HasTC(TCI_CREATURE_OPINION_OF_HERO), creatures);
    for (std::list<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        CThingAICreature* creature = *it;
        if (IS_THING_ALIVE(creature)) {
            CTCCreatureOpinionOfHero* ptc_opinion;
            if (creature->GetTC(&ptc_opinion) && ptc_opinion->KnowsOfDeed(handle, flag))
                return true;
        }
    }
    return false;
}
