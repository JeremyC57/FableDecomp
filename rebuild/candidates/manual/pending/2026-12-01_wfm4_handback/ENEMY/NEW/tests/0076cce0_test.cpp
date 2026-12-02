// Leaf: ?IsEnemyOf@CTCEnemy@@ABE_NABVCThing@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTHING_SCRIPTSUPERVISION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_REPORTCRIMES
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CCREATUREDEF_RESPAWNWAIT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCEnemy.h"
#include "engine/CIsIntelligentPointerToThing.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCScriptedControl.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CCreatureDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/NGlobalConsole.h"
#include "engine/NCreatureAI.h"
#include "engine/CFaction.h"
#include "engine/CDefinitionManager.h"
#include "stlport/fable_algorithm.h"

bool CTCEnemy::IsEnemyOf(const CThing& thing) const
{
    if (&thing == &GetParentThing())
        return false;
    if (std::find_if(AllyThings.begin(), AllyThings.end(),
                     CIsIntelligentPointerToThing(thing)) != AllyThings.end())
        return false;
    std::list<CIntelligentPointer<const CThing> >::const_iterator things_it =
        std::find(EnemyThings.begin(), EnemyThings.end(), &thing);
    if (things_it != EnemyThings.end())
        return true;
    if (GetParentThing().GetTypeFlags() & 8) {
        const CThingCreatureBase& creature =
            *GFDebugDynamicCast(&GetParentThing(), (const CThingCreatureBase*)0);
        const CTCCreatureOpinionOfHero* ptc_opinion = 0;
        GetParentThing().PeekTC(&ptc_opinion);
        const CTCVillageMember* ptc_village_member;
        if (thing.GetType() == 2) {
            const CTCScriptedControl* ptc_control;
            if (GetParentThing().PeekTC(&ptc_village_member)) {
                CTCVillage* ptc_village = ptc_village_member->GetPVillage();
                if (ptc_village) {
                    CDefPointer<const CRegionDef> region_def =
                        PeekWorldMap().GetRegion(PeekWorldMap().GetLoadedRegion()).GetPRegionDef();
                    if (region_def.Get() && region_def.Get()->UseCrimes) {
                        if (ptc_village->IsHeroEnemyBecauseOfCrime()) {
                            if (NGlobalConsole::GTargetingFugitiveMakeThingsEnemies)
                                return true;
                        } else if (!GetParentThing().IsUnderScriptSupervision()) {
                            CDefPointer<const CCreatureDef> pcreature_def(NULL_DEF);
                            GetParentThing().PeekBaseDef().GetSubDef(&pcreature_def);
                            if (pcreature_def.IsNull() || pcreature_def->CreatureGroup != 4)
                                return false;
                        }
                    }
                }
            }
            if (ptc_opinion && ptc_opinion->IsHeroOpinionEnemy() &&
                !(GetParentThing().PeekTC(&ptc_control) && ptc_control->IsActive()))
                return true;
            if (&thing == creature.GetPLastAttackedByCreature() &&
                (!ptc_opinion || ptc_opinion->IsHeroOpinionEnemy()))
                return true;
        }
    }
    if (PFaction) {
        const CTCEnemy* penemies_enemy_tc;
        // FableWin line 362 success-asserts this expression. Release still evaluates it.
        thing.PeekTC(&penemies_enemy_tc);
        if (penemies_enemy_tc->PFaction && PFaction->IsEnemyOfFaction(*penemies_enemy_tc->PFaction)) {
            if (GetParentThing().GetType() == 1)
                return !NCreatureAI::IsOverridingFactionEnemyOnTarget(
                    GFDebugPDynamicCast(&GetParentThing(), (const CThingAICreature*)0), &thing);
            return true;
        }
    }
    return false;
}
// ---- Behaviour harness (wfm4 ENEMY, R-WFM4-1) ----
// Everything above this line is the row source 0x0076CCE0, byte for byte: the same opt-ins, the same engine headers and the
// CTCEnemy::IsEnemyOf body. Below, the externals that body calls are defined as instrumented stubs on the real classes, and
// the body is driven through table-driven scenarios. Device notes:
//  - Grant<> is the explicit-instantiation member-pointer grant: an explicit instantiation may name a private or protected
//    member, so the harness reaches CTCEnemy::IsEnemyOf, the CTCEnemy lists and the CThing fields without touching any header.
//  - Things, collaborator TCs, the world map, the region, the faction and the definition manager are zeroed storage typed as the
//    real engine class. The leaf makes no virtual call on any of them; its only indirect calls are CIVCountedPointeeBase::Delete
//    (vtable +0x04, every CDefPointer release) and the const CDefClassBase::GetPSubDefInfo (vtable +0x38, inside GetSubDef).
//  - So only the definitions carry a vtable: DefFixture<T> derives from the real CThingBaseDef / CRegionDef / CCreatureDef and
//    overrides Delete (counted), the const GetPSubDefInfo (served) and the three pure virtuals.
//  - The CTCEnemy under test is built by the real (declared) constructor; its definition below is a fixture body.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>

template<class Tag, typename Tag::type M> struct Grant { friend typename Tag::type Member(Tag) { return M; } };
struct EnemyIsEnemyOf { typedef bool (CTCEnemy::*type)(const CThing&) const; friend type Member(EnemyIsEnemyOf); };
struct EnemyEnemyThings { typedef std::list<CIntelligentPointer<const CThing> > CTCEnemy::*type; friend type Member(EnemyEnemyThings); };
struct EnemyAllyThings { typedef std::list<CIntelligentPointer<const CThing> > CTCEnemy::*type; friend type Member(EnemyAllyThings); };
struct EnemyFaction { typedef const CFaction* CTCEnemy::*type; friend type Member(EnemyFaction); };
struct ThingComponents {
    typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThing::*type;
    friend type Member(ThingComponents);
};
struct ThingUsing { typedef std::bitset<274> CThing::*type; friend type Member(ThingUsing); };
struct ThingFlags { typedef unsigned long CThing::*type; friend type Member(ThingFlags); };
struct ThingBaseDef { typedef CDefPointer<const CThingBaseDef> CThing::*type; friend type Member(ThingBaseDef); };
struct CreatureLastAttacker { typedef CIntelligentPointer<CThingCreatureBase> CThingCreatureBase::*type; friend type Member(CreatureLastAttacker); };
struct RegionDef { typedef CDefPointer<const CRegionDef> CRegion::*type; friend type Member(RegionDef); };
template struct Grant<EnemyIsEnemyOf, &CTCEnemy::IsEnemyOf>;
template struct Grant<EnemyEnemyThings, &CTCEnemy::EnemyThings>;
template struct Grant<EnemyAllyThings, &CTCEnemy::AllyThings>;
template struct Grant<EnemyFaction, &CTCEnemy::PFaction>;
template struct Grant<ThingComponents, &CThing::Components>;
template struct Grant<ThingUsing, &CThing::UsingComponents>;
template struct Grant<ThingFlags, &CThing::ThingTypeFlags>;
template struct Grant<ThingBaseDef, &CThing::PBaseDef>;
template struct Grant<CreatureLastAttacker, &CThingCreatureBase::PLastAttackedByCreature>;
template struct Grant<RegionDef, &CRegion::PDef>;

// ---- event log ----
static char events[64];
static int event_count, world_peeks, failures, scenario;
static void check(bool ok, const char* what) {
    if (!ok) { if (failures < 20) printf("scenario %d: %s\n", scenario, what); ++failures; }
}
static void event(char code) { if (event_count >= 63) abort(); events[event_count++] = code; events[event_count] = 0; }

// ---- CCharString (StatGetTypeName builds one) ----
static int live_strings;
CCharString::CCharString(const char* text, long length) : PStringData(0) {
    if (length < 0) length = (long)strlen(text);
    PStringData = (CCharStringData*)malloc(sizeof(CCharStringData)); memset(PStringData, 0, sizeof(CCharStringData));
    char* copy = (char*)malloc(length + 1); memcpy(copy, text, length); copy[length] = 0;
    memcpy(PStringData, &copy, sizeof(copy)); memcpy((char*)PStringData + 4, &length, sizeof(length));
    ++live_strings;
}
CCharString::~CCharString() {
    if (PStringData) { free((void*)PStringData->Data.PeekData()); free(PStringData); --live_strings; }
}
static const char* chars(const CCharString& text) {
    CCharStringData* data; memcpy(&data, &text, sizeof(data)); return data ? data->Data.PeekData() : "";
}

// ---- intelligent pointers: the handle stores the object; every resolution is logged ----
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { event('I'); return (CBaseObject*)PData; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = (CBaseObjectPointer*)item; }

// ---- zeroed storage typed as the real class ----
template<class T> struct Storage {
    union { double align; void* pointer; char bytes[sizeof(T)]; } u;
    T& get() { return *reinterpret_cast<T*>(u.bytes); }
    void clear() { memset(u.bytes, 0, sizeof(u.bytes)); }
};

// ---- definitions: the real def classes with counted Delete and a served sub-def lookup ----
static int deletes;
static const CDefClassBase::CSubDefInfo* served_info;
static const CDefClassBase* subdef_owner;
template<class Def> class DefFixture : public Def {
public:
    DefFixture() { this->IVRefCount = 1; this->PDefManager = 0; }
    virtual void Delete() const { ++deletes; }
    virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString& name) const {
        event('D');
        check(this == subdef_owner, "GetPSubDefInfo on the parent's base def");
        check(strcmp(chars(name), "CCreatureDef") == 0, "sub-def class name");
        return served_info;
    }
    virtual CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) { abort(); }
    virtual void Transfer(CPersistContext&) { abort(); }
    virtual void Copy(const CDefClassBase*) { abort(); }
    virtual unsigned long GetSizeofClass() { abort(); }
};
// Declared members of the def hierarchy that the fixtures' vtables and constructors reach (none is called by the leaf).
void CIVCountedPointeeBase::Delete() const { abort(); }
CResource::CResource() : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0) {}
CResource::~CResource() {}
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
CDefClassBase::CDefClassBase(const CDefClassBase&) : PDefManager(0), GlobalIndex(0) {}
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
    CDefClassBase::GetPSubDefInfoMap() { abort(); }
CParentDefClassBase::CParentDefClassBase() : CDefClassBase(*this), InstantiationName_TablePos(0) {}
CParentDefClassBase::~CParentDefClassBase() {}
CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CParentDefClassBase::IsParentDef() const { abort(); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
    CParentDefClassBase::GetPSubDefInfoMap() { abort(); }
CSubDefClassBase::CSubDefClassBase() : CDefClassBase(*this) {}

// ---- the TC base and CTCEnemy: the declared constructors, fixture bodies; virtuals the vtables reach abort ----
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) {}
CTCBase::~CTCBase() {}
void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
void CTCBase::Copy(const CTCBase&) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString&) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
CTCEnemy::CTCEnemy(CThing& thing)
    : CTCBase(thing), FriendsWithEverythingFlag(false), EnableFollowersEnemyProxy(false), PFaction(0) {}
CTCEnemy::~CTCEnemy() {}
ETCInterfaceType CTCEnemy::GetInterfaceType() const { return StatGetInterfaceType(); }
CCharString CTCEnemy::GetClassTypeName() const { abort(); }
void CTCEnemy::OnInitialActivate() { abort(); }
bool CTCEnemy::IsComponentSerialisable() const { abort(); }
void CTCEnemy::OnSerialise(CPersistContext&, bool) { abort(); }

// ---- the world the scenarios set up ----
static Storage<CThingAICreature> parent, other;   // the enemy TC's owner and an unrelated creature
static Storage<CThing> hero, villager, outsider;  // targets: the hero (type 2), a villager (type 1), a third thing
static Storage<CTCCreatureOpinionOfHero> opinion;
static Storage<CTCVillageMember> member;
static Storage<CTCVillage> village;
static Storage<CTCScriptedControl> control;
static Storage<CWorldMap> world;
static Storage<CRegion> region;
static Storage<CFaction> my_faction, their_faction;
static Storage<CDefinitionManager> manager;
static DefFixture<CThingBaseDef>* base_def;
static DefFixture<CRegionDef>* region_def;
static DefFixture<CCreatureDef>* creature_def;
static CDefClassBase::CSubDefInfo creature_info;
static CTCEnemy* enemy_tc;        // under test, on parent
static CTCEnemy* target_enemy_tc; // the target's own enemy TC
static const CThing* current_target;

static bool village_present, opinion_enemy, control_active, under_supervision, factions_enemy, overriding;
static const long LOADED_REGION = 7;
static const long CREATURE_DEF_INDEX = 77;
namespace NGlobalConsole { bool GTargetingFugitiveMakeThingsEnemies; }

bool CThing::IsUnderScriptSupervision() const {
    event('S'); check(this == &static_cast<CThing&>(parent.get()), "IsUnderScriptSupervision on the parent"); return under_supervision;
}
const CWorldMap& CTCBase::PeekWorldMap() const {
    ++world_peeks; check(this == enemy_tc, "PeekWorldMap on the enemy TC"); return world.get();
}
long CWorldMap::GetLoadedRegion() const { event('L'); check(this == &world.get(), "GetLoadedRegion on the world map"); return LOADED_REGION; }
const CRegion& CWorldMap::GetRegion(long index) const {
    event('R'); check(this == &world.get() && index == LOADED_REGION, "GetRegion(loaded region)"); return region.get();
}
CTCVillage* CTCVillageMember::GetPVillage() const {
    event('V'); check(this == &member.get(), "GetPVillage on the parent's member TC"); return village_present ? &village.get() : 0;
}
bool CTCCreatureOpinionOfHero::IsHeroOpinionEnemy() const {
    event('O'); check(this == &opinion.get(), "IsHeroOpinionEnemy on the parent's opinion TC"); return opinion_enemy;
}
bool CTCScriptedControl::IsActive() const {
    event('A'); check(this == &control.get(), "IsActive on the parent's control TC"); return control_active;
}
bool CFaction::IsEnemyOfFaction(const CFaction& faction) const {
    event('F'); check(this == &my_faction.get() && &faction == &their_faction.get(), "IsEnemyOfFaction(my faction, their faction)");
    return factions_enemy;
}
bool FABLE_FASTCALL NCreatureAI::IsOverridingFactionEnemyOnTarget(const CThingAICreature* creature, const CThing* target) {
    event('X'); check(creature == &parent.get() && target == current_target, "IsOverridingFactionEnemyOnTarget(parent, target)");
    return overriding;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    event('G'); check(this == &manager.get() && index == CREATURE_DEF_INDEX, "GetPDefFromGlobalIndex(creature def index)");
    CDefPointer<CDefClassBase> out;
    out.Object = creature_def;
    creature_def->AddRef();
    return out;
}
bool FABLE_FASTCALL GFAssertFailed(const char*, const char*, const char*, unsigned long) { abort(); }

// ---- thing set-up through the real members ----
static void make_thing(CThing& thing, unsigned char type, unsigned long flags) {
    thing.Type = type;
    thing.*Member(ThingFlags()) = flags;
    new (&(thing.*Member(ThingComponents()))) CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >();
}
static void attach_tc(CThing& thing, ETCInterfaceType id, CTCBase* tc) {
    CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >& map = thing.*Member(ThingComponents());
    std::pair<ETCInterfaceType,CTCBase*>* at = map.begin();
    while (at != map.end() && at->first < id) ++at;
    map.insert(at, std::pair<ETCInterfaceType,CTCBase*>(id, tc));
    (thing.*Member(ThingUsing()))._M_w[id / 32] |= 1UL << (id % 32);
}
static void detach_all(CThing& thing) {
    CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >& map = thing.*Member(ThingComponents());
    map.erase(map.begin(), map.end());
    memset(&(thing.*Member(ThingUsing())), 0, sizeof(std::bitset<274>));
}

enum { TGT_SELF, TGT_HERO, TGT_VILLAGER };
struct Case {
    const char* name;
    int target;
    unsigned char parent_type; unsigned long parent_flags;
    const char* allies;  // letters: h hero, v villager, o other, s self (the parent)
    const char* enemies;
    bool has_opinion, opinion_enemy;
    bool has_member, village;
    int region_def;      // 0 none, 1 UseCrimes false, 2 UseCrimes true
    bool crime, console, supervision;
    int creature_group;  // -1 no sub-def info
    bool has_control, control_active;
    bool attacked_by_target;
    bool my_faction, target_tc, target_faction, factions_enemy, overriding;
    bool expect;
    const char* expect_events;
};
static const Case cases[] = {
  // name                 target       ptype flags allies enem  opn   oEn   mem   vil   rd cri   con   sup   grp ctl   act   atk   myF   tTC   tF    fEn   ovr   expect events
  {"self",                TGT_SELF,     1, 8, "h",  "s",  true, true, false,false,0, false,false,false,-1,false,false,false,true, true, true, true, false,false,""},
  {"ally",                TGT_HERO,     1, 8, "oh", "h",  true, true, false,false,0, false,false,false,-1,false,false,true, false,false,false,false,false,false,"II"},
  {"listed enemy",        TGT_HERO,     1, 8, "o",  "vh", false,false,false,false,0, false,false,false,-1,false,false,false,false,false,false,false,false,true, "III"},
  {"not a creature",      TGT_HERO,     3, 0, "",   "",   true, true, false,false,0, false,false,false,-1,false,false,true, false,false,false,false,false,false,""},
  {"villager target",     TGT_VILLAGER, 1, 8, "",   "",   true, true, false,false,0, false,false,false,-1,false,false,true, false,false,false,false,false,false,""},
  {"opinion enemy",       TGT_HERO,     1, 8, "",   "",   true, true, false,false,0, false,false,false,-1,false,false,false,false,false,false,false,false,true, "O"},
  {"scripted, other hit", TGT_HERO,     1, 8, "",   "",   true, true, false,false,0, false,false,false,-1,true, true, false,false,false,false,false,false,false,"OAI"},
  {"scripted idle",       TGT_HERO,     1, 8, "",   "",   true, true, false,false,0, false,false,false,-1,true, false,false,false,false,false,false,false,true, "OA"},
  {"scripted, hero hit",  TGT_HERO,     1, 8, "",   "",   true, true, false,false,0, false,false,false,-1,true, true, true, false,false,false,false,false,true, "OAIO"},
  {"hit, not enemy",      TGT_HERO,     1, 8, "",   "",   true, false,false,false,0, false,false,false,-1,false,false,true, false,false,false,false,false,false,"OIO"},
  {"hit, no opinion",     TGT_HERO,     1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,true, false,false,false,false,false,true, "I"},
  {"no village",          TGT_HERO,     1, 8, "",   "",   false,false,true, false,2, true, true, false,-1,false,false,false,false,false,false,false,false,false,"VI"},
  {"no region def",       TGT_HERO,     1, 8, "",   "",   false,false,true, true, 0, true, true, false,-1,false,false,false,false,false,false,false,false,false,"VLRI"},
  {"crimes off",          TGT_HERO,     1, 8, "",   "",   false,false,true, true, 1, true, true, false,-1,false,false,false,false,false,false,false,false,false,"VLRI"},
  {"fugitive console",    TGT_HERO,     1, 8, "",   "",   true, false,true, true, 2, true, true, false,-1,false,false,false,false,false,false,false,false,true, "VLR"},
  {"criminal, no console",TGT_HERO,     1, 8, "",   "",   true, true, true, true, 2, true, false,false,-1,false,false,false,false,false,false,false,false,true, "VLRO"},
  {"supervised",          TGT_HERO,     1, 8, "",   "",   true, true, true, true, 2, false,false,true, -1,false,false,false,false,false,false,false,false,true, "VLRSO"},
  {"no creature def",     TGT_HERO,     1, 8, "",   "",   true, true, true, true, 2, false,false,false,-1,false,false,true, true, true, true, true, false,false,"VLRSD"},
  {"group 3",             TGT_HERO,     1, 8, "",   "",   true, true, true, true, 2, false,false,false, 3,false,false,true, true, true, true, true, false,false,"VLRSDG"},
  {"group 4",             TGT_HERO,     1, 8, "",   "",   true, true, true, true, 2, false,false,false, 4,false,false,false,false,false,false,false,false,true, "VLRSDGO"},
  {"group 4, friendly",   TGT_HERO,     1, 8, "",   "",   true, false,true, true, 2, false,false,false, 4,false,false,false,false,false,false,false,false,false,"VLRSDGOI"},
  {"faction, AI",         TGT_VILLAGER, 1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,true, true, true, true, false,true, "F X"},
  {"faction, overridden", TGT_VILLAGER, 1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,true, true, true, true, true, false,"F X"},
  {"faction, not AI",     TGT_VILLAGER, 4, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,true, true, true, true, false,true, "F"},
  {"faction, not enemy",  TGT_VILLAGER, 1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,true, true, true, false,false,false,"F"},
  {"target unaligned",    TGT_VILLAGER, 1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,true, true, false,true, false,false,""},
  {"me unaligned",        TGT_VILLAGER, 1, 8, "",   "",   false,false,false,false,0, false,false,false,-1,false,false,false,false,true, true, true, false,false,""},
  {"hero after opinion",  TGT_HERO,     1, 8, "",   "",   true, false,false,false,0, false,false,false,-1,false,false,false,true, true, true, true, false,true, "OIF X"},
  {"object, faction",     TGT_HERO,     3, 0, "",   "",   true, true, false,false,0, false,false,false,-1,false,false,false,true, true, true, true, false,true, "F"},
};

static const CThing* thing_for(char code) {
    switch (code) {
    case 'h': return &hero.get();
    case 'v': return &villager.get();
    case 'o': return &outsider.get();
    case 's': return &static_cast<CThing&>(parent.get());
    }
    abort();
}
static void fill(std::list<CIntelligentPointer<const CThing> >& list, const char* codes) {
    list.clear();
    for (; *codes; ++codes) list.push_back(CIntelligentPointer<const CThing>(thing_for(*codes)));
}
static void clear_list(std::list<CIntelligentPointer<const CThing> >& list) { list.clear(); }

static void run(const Case& c) {
    CThing& me = parent.get();
    detach_all(me); detach_all(hero.get()); detach_all(villager.get());
    me.Type = c.parent_type;
    me.*Member(ThingFlags()) = c.parent_flags;
    if (c.has_opinion) attach_tc(me, CTCCreatureOpinionOfHero::StatGetInterfaceType(), &opinion.get());
    if (c.has_member) attach_tc(me, CTCVillageMember::StatGetInterfaceType(), &member.get());
    if (c.has_control) attach_tc(me, CTCScriptedControl::StatGetInterfaceType(), &control.get());
    attach_tc(me, CTCEnemy::StatGetInterfaceType(), enemy_tc);
    const CThing& target = c.target == TGT_SELF ? static_cast<const CThing&>(me) : (c.target == TGT_HERO ? hero.get() : villager.get());
    current_target = &target;
    if (c.target_tc && c.target != TGT_SELF) attach_tc(const_cast<CThing&>(target), CTCEnemy::StatGetInterfaceType(), target_enemy_tc);
    fill(enemy_tc->*Member(EnemyAllyThings()), c.allies);
    fill(enemy_tc->*Member(EnemyEnemyThings()), c.enemies);
    enemy_tc->*Member(EnemyFaction()) = c.my_faction ? &my_faction.get() : 0;
    target_enemy_tc->*Member(EnemyFaction()) = c.target_faction ? &their_faction.get() : 0;
    opinion_enemy = c.opinion_enemy;
    village_present = c.village;
    region_def->UseCrimes = c.region_def == 2;
    (region.get().*Member(RegionDef())).Release();
    if (c.region_def) { region_def->AddRef(); (region.get().*Member(RegionDef())).Object = region_def; }
    village.get().IsEnemyBecauseOfCrime = c.crime;
    NGlobalConsole::GTargetingFugitiveMakeThingsEnemies = c.console;
    under_supervision = c.supervision;
    served_info = c.creature_group >= 0 ? &creature_info : 0;
    creature_def->CreatureGroup = c.creature_group;
    control_active = c.control_active;
    (parent.get().*Member(CreatureLastAttacker())).Set(c.attacked_by_target ? (CThingCreatureBase*)&target : &other.get());
    factions_enemy = c.factions_enemy;
    overriding = c.overriding;

    const unsigned long base_refs = base_def->IVRefCount, region_refs = region_def->IVRefCount, creature_refs = creature_def->IVRefCount;
    const int strings = live_strings;
    event_count = 0; events[0] = 0; world_peeks = 0; deletes = 0;
    bool result = (enemy_tc->*Member(EnemyIsEnemyOf()))(target);

    char expected[64]; int n = 0;
    for (const char* e = c.expect_events; *e; ++e) if (*e != ' ') expected[n++] = *e;
    expected[n] = 0;
    check(result == c.expect, "return value");
    if (strcmp(events, expected) != 0) { printf("scenario %d (%s): events '%s' expected '%s'\n", scenario, c.name, events, expected); ++failures; }
    check(world_peeks == (strchr(expected, 'L') ? 2 : 0), "PeekWorldMap once for the map, once for the loaded region");
    check(base_def->IVRefCount == base_refs, "base def references balanced");
    check(region_def->IVRefCount == region_refs, "region def references balanced");
    check(creature_def->IVRefCount == creature_refs, "creature def references balanced");
    check(deletes == 0, "no definition deleted");
    check(live_strings == strings, "type-name string released");
    if (result != c.expect) printf("scenario %d (%s): returned %d\n", scenario, c.name, (int)result);
}

int main() {
    parent.clear(); other.clear(); hero.clear(); villager.clear(); outsider.clear();
    opinion.clear(); member.clear(); village.clear(); control.clear(); world.clear(); region.clear();
    my_faction.clear(); their_faction.clear(); manager.clear();
    base_def = new DefFixture<CThingBaseDef>();
    region_def = new DefFixture<CRegionDef>();
    creature_def = new DefFixture<CCreatureDef>();
    base_def->PDefManager = &manager.get();
    subdef_owner = base_def;
    creature_info.DefIndex = CREATURE_DEF_INDEX; creature_info.OriginalParentDefIndex = 0;

    make_thing(parent.get(), 1, 8);
    make_thing(other.get(), 1, 8);
    make_thing(hero.get(), 2, 8);
    make_thing(villager.get(), 1, 8);
    make_thing(outsider.get(), 5, 0);
    base_def->AddRef();
    (parent.get().*Member(ThingBaseDef())).Object = base_def;

    CTCEnemy* mine = new CTCEnemy(parent.get());
    CTCEnemy* theirs = new CTCEnemy(villager.get());
    check(&mine->GetParentThing() == &static_cast<CThing&>(parent.get()), "fixture constructor binds the parent");
    enemy_tc = mine; target_enemy_tc = theirs;

    for (scenario = 0; scenario < (int)(sizeof(cases) / sizeof(cases[0])); ++scenario) run(cases[scenario]);

    // The same TC answers per target: the hero is listed as an enemy and the villager as an ally, at once.
    scenario = 100;
    detach_all(parent.get()); detach_all(hero.get()); detach_all(villager.get());
    parent.get().Type = 1; parent.get().*Member(ThingFlags()) = 8;
    attach_tc(parent.get(), CTCEnemy::StatGetInterfaceType(), mine);
    fill(mine->*Member(EnemyAllyThings()), "v");
    fill(mine->*Member(EnemyEnemyThings()), "oh");
    mine->*Member(EnemyFaction()) = 0;
    (parent.get().*Member(CreatureLastAttacker())).Set(&other.get());
    event_count = 0;
    check((mine->*Member(EnemyIsEnemyOf()))(hero.get()), "listed hero is an enemy");
    check((mine->*Member(EnemyIsEnemyOf()))(villager.get()) == false, "allied villager is not an enemy");
    check((mine->*Member(EnemyIsEnemyOf()))(outsider.get()), "listed outsider is an enemy");
    check((mine->*Member(EnemyIsEnemyOf()))(static_cast<CThing&>(parent.get())) == false, "never its own enemy");

    clear_list(mine->*Member(EnemyAllyThings())); clear_list(mine->*Member(EnemyEnemyThings()));
    (region.get().*Member(RegionDef())).Release();
    (parent.get().*Member(ThingBaseDef())).Release();
    check(base_def->IVRefCount == 1 && region_def->IVRefCount == 1 && creature_def->IVRefCount == 1, "fixtures hold the last reference");
    delete mine; delete theirs;
    check(live_strings == 0, "no string leaked");
    if (failures) { printf("0076cce0_TEST FAIL (%d)\n", failures); return 1; }
    printf("%d scenarios\n", (int)(sizeof(cases) / sizeof(cases[0])) + 1);
    puts("0076cce0_TEST PASS");
    return 0;
}
