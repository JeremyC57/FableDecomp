// struct std::_List_iterator<class CThingAICreature *, struct std::_Nonconst_traits<class CThingAICreature *>> __fastcall std::find<struct std::_List_iterator<class CThingAICreature *, struct std::_Nonc
// Leaf: ??$find@U?$_List_iterator@PAVCThingAICreature@@U?$_Nonconst_traits@PAVCThingAICreature@@@std@@@std@@PAVCThingAICreature@@@std@@YI?AU?$_List_iterator@PAVCThingAICreature@@U?$_Nonconst_traits@PAVCThingAICreature@@@std@@@0@U10@0ABQAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C4FC0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x006C6040 (CTCHeroOpinionDeedLog::InformRelevantThingsOfDeed) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$find@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@std@@PA....
// Model: the caller 0x006C6040's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDTYPE_QUERY_PASS28
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#define FABLE_RETAIL_DEED_WITNESS_PASS28
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTCSLEEP
#define FABLE_RETAIL_CTCSLEEP_WAKE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCOWNEDENTITY
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGEMEMBER
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_INFORM
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CDefClassBase.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
namespace std {
template<class _InputIter, class _Tp> inline _InputIter FABLE_FASTCALL find(_InputIter first, _InputIter last, const _Tp& val)
{
    while (first != last && !(*first == val))
        ++first;
    return first;
}
}
#include "engine/ThingAlive.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/COpinionDeed.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CThingFilter_IsEligibleWitness.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCSleep.h"
namespace NGlobalConsole {
extern bool EnableUnknownThreatDeedPostings;
}
#ifdef _MSC_VER
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<const CThing>& thing) {
    if (thing != 0) {
        if (!thing->IsDead()) return true;
    }
    return false;
}
template std::_List_iterator<CThingAICreature *, std::_Nonconst_traits<CThingAICreature *> > __fastcall std::find<std::_List_iterator<CThingAICreature *, std::_Nonconst_traits<CThingAICreature *> >, CThingAICreature *>(std::_List_iterator<CThingAICreature *, std::_Nonconst_traits<CThingAICreature *> >, std::_List_iterator<CThingAICreature *, std::_Nonconst_traits<CThingAICreature *> >, CThingAICreature *const &);
