// Table-driven behavior test. EnemyDecision uses test collaborators for world and component
// services and a reference-counting test handle. Its statements match the production member.
// The test uses the shared intelligent pointer and its raw equality operation.
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <list>

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#include "engine/CBaseObject.h"
#include "engine/CBaseObjectPointer.h"
#include "engine/CIntelligentPointer.h"

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return PData ? PData->object : 0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
    PData = object ? object->IntelligentPointer : 0;
}


static void check(bool ok, const char* text) {
    if (!ok) { fprintf(stderr, "%s\n",text); exit(1); }
}
enum Event { OpinionQuery, MemberQuery, ControlQuery, EnemyQuery, LookupVillage, WorldMap,
    LoadedRegion, LookupRegion, Supervision, LookupDef, OpinionAnswer, ControlAnswer,
    LastAttacker, FactionAnswer, OverrideAnswer, RegionDrop, CreatureDrop, EventCount };
struct Trace {
    int counts[EventCount]; int drops[4]; int used;
    void reset() { for (int i=0;i<EventCount;++i) counts[i]=0; used=0; }
    void add(Event e) { ++counts[e]; if (e==RegionDrop || e==CreatureDrop) { check(used<4,"delete overflow"); drops[used++]=e; } }
} trace;

class TestThing;
enum ENullDef {NULL_DEF};
class CountedDef {
public:
    explicit CountedDef(Event kind) : references(0), deleted(0), tag(kind) {}
    void Retain() const { ++references; }
    void Release() const { check(references>0,"invalid refcount"); if (--references==0) Delete(); }
    virtual void Delete() const { ++deleted; trace.add(tag); }
    mutable int references, deleted;
private:
    Event tag;
};
template<class T> class TestDefPointer {
public:
    TestDefPointer(ENullDef) : object(0) {}
    explicit TestDefPointer(T* ptr) : object(ptr) { if(object) object->Retain(); }
    TestDefPointer(const TestDefPointer& other) : object(other.object) { if(object) object->Retain(); }
    ~TestDefPointer() { if(object) object->Release(); }
    void Reset(T* ptr) { if(object) object->Release(); object=ptr; if(object) object->Retain(); }
    T* Get() const { return object; }
    T* operator->() const { return object; }
    bool IsNull() const { return object==0; }
private:
    T* object;
    TestDefPointer& operator=(const TestDefPointer&);
};
class TestCreatureDef : public CountedDef {
public:
    TestCreatureDef() : CountedDef(CreatureDrop), CreatureGroup(0) {}
    long CreatureGroup;
};
class TestRegionDef : public CountedDef {
public:
    TestRegionDef() : CountedDef(RegionDrop), UseCrimes(false) {}
    bool UseCrimes;
};
class TestThingBaseDef {
public:
    bool GetSubDef(TestDefPointer<const TestCreatureDef>* out) const { trace.add(LookupDef); out->Reset(def); return def!=0; }
    const TestCreatureDef* def;
};
class TestRegion {
public:
    TestDefPointer<const TestRegionDef> GetPRegionDef() const { return TestDefPointer<const TestRegionDef>(def); }
    const TestRegionDef* def;
};
class TestWorldMap {
public:
    long GetLoadedRegion() const { trace.add(LoadedRegion); return index; }
    const TestRegion& GetRegion(long i) const { trace.add(LookupRegion); check(i==index,"loaded region index"); return region; }
    long index;
    TestRegion region;
};
class TestTCVillage {
public:
    bool IsHeroEnemyBecauseOfCrime() const { return hostile; }
    bool hostile;
};
class TestTCVillageMember {
public:
    TestTCVillage* GetPVillage() const { trace.add(LookupVillage); return village; }
    TestTCVillage* village;
};
class TestTCCreatureOpinionOfHero {
public:
    bool IsHeroOpinionEnemy() const { trace.add(OpinionAnswer); return enemy; }
    bool enemy;
};
class TestTCScriptedControl {
public:
    bool IsActive() const { trace.add(ControlAnswer); return active; }
    bool active;
};
class TestFaction {
public:
    bool IsEnemyOfFaction(const TestFaction& other) const { trace.add(FactionAnswer); return &other==enemy; }
    const TestFaction* enemy;
};
template<template<class> class DefHandle> class EnemyDecision;
typedef EnemyDecision<TestDefPointer> TestEnemy;
class TestThing : public CBaseObject {
    CBaseObjectPointer handle;
public:
    TestThing() : type(0),flags(0),supervised(false),opinion(0),member(0),control(0),enemy(0) {
        base.def=0;
        handle.object=this;
        handle.refcount=0;
        IntelligentPointer=&handle;
    }
    unsigned long GetType() const { return type; }
    unsigned long GetTypeFlags() const { return flags; }
    bool IsUnderScriptSupervision() const { trace.add(Supervision); return supervised; }
    const TestThingBaseDef& PeekBaseDef() const { return base; }
    bool PeekTC(const TestTCCreatureOpinionOfHero** out) const { trace.add(OpinionQuery); if(!opinion) return false; *out=opinion; return true; }
    bool PeekTC(const TestTCVillageMember** out) const { trace.add(MemberQuery); if(!member) return false; *out=member; return true; }
    bool PeekTC(const TestTCScriptedControl** out) const { trace.add(ControlQuery); if(!control) return false; *out=control; return true; }
    bool PeekTC(const TestEnemy** out) const { trace.add(EnemyQuery); if(!enemy) return false; *out=enemy; return true; }
    unsigned long type,flags;
    bool supervised;
    TestThingBaseDef base;
    const TestTCCreatureOpinionOfHero* opinion;
    const TestTCVillageMember* member;
    const TestTCScriptedControl* control;
    const TestEnemy* enemy;
};
class TestThingCreatureBase : public TestThing {
public:
    TestThingCreatureBase() : attacker(0) {}
    TestThingCreatureBase* GetPLastAttackedByCreature() const { trace.add(LastAttacker); return attacker; }
    TestThingCreatureBase* attacker;
};
class TestThingAICreature : public TestThingCreatureBase {};
template<class From,class To> To* GFDebugDynamicCast(From* value,To*) { return static_cast<To*>(value); }
template<class From,class To> To GFDebugPDynamicCast(From value,To) { return static_cast<To>(value); }
namespace NGlobalConsole { bool GTargetingFugitiveMakeThingsEnemies; }
namespace NCreatureAI {
    const TestThingAICreature* expected_owner;
    const TestThing* expected_target;
    bool override_enemy;
    bool IsOverridingFactionEnemyOnTarget(const TestThingAICreature* owner,const TestThing* target) {
        trace.add(OverrideAnswer); check(owner==expected_owner && target==expected_target,"override arguments");
        return override_enemy;
    }
}
class TestIsIntelligentPointerToThing {
public:
    explicit TestIsIntelligentPointerToThing(const TestThing& thing) : Thing(thing) {}
    bool operator()(const CIntelligentPointer<const TestThing>& value) const { return value == &Thing; }
private:
    const TestThing& Thing;
};
template<template<class> class CDefPointer> class EnemyDecision {
    typedef TestCreatureDef CCreatureDef;
    typedef TestIsIntelligentPointerToThing CIsIntelligentPointerToThing;
    typedef TestRegionDef CRegionDef;
    typedef TestTCCreatureOpinionOfHero CTCCreatureOpinionOfHero;
    typedef TestTCScriptedControl CTCScriptedControl;
    typedef TestTCVillage CTCVillage;
    typedef TestTCVillageMember CTCVillageMember;
    typedef TestThing CThing;
    typedef TestThingAICreature CThingAICreature;
    typedef TestThingCreatureBase CThingCreatureBase;
    typedef EnemyDecision<CDefPointer> CTCEnemy;
public:
    EnemyDecision(const TestThing& owner,const TestWorldMap& world) : PFaction(0), parent(owner), map(world) {}
    const TestThing& GetParentThing() const { return parent; }
    const TestWorldMap& PeekWorldMap() const { trace.add(WorldMap); return map; }
    std::list<CIntelligentPointer<const TestThing> > AllyThings,EnemyThings;
    const TestFaction* PFaction;
    bool IsEnemyOf(const TestThing& thing) const;
private:
    const TestThing& parent;
    const TestWorldMap& map;
};
#define FABLE_RETAIL_ASSERT(c) ((void)0)

template<template<class> class CDefPointer>
bool EnemyDecision<CDefPointer>::IsEnemyOf(const CThing& thing) const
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

struct Fixture {
    TestWorldMap world;
    TestThingAICreature owner;
    TestThingCreatureBase target, bystander;
    TestEnemy ours, theirs;
    TestTCVillage village;
    TestTCVillageMember member;
    TestTCCreatureOpinionOfHero opinion;
    TestTCScriptedControl control;
    TestFaction oursFaction, theirFaction;
    TestRegionDef region;
    TestCreatureDef creature;
    Fixture() : ours(owner,world), theirs(target,world) {
        world.index=37; world.region.def=&region; target.enemy=&theirs;
        member.village=&village; owner.member=&member;
        region.UseCrimes=true; village.hostile=false; opinion.enemy=false; control.active=false;
        theirs.PFaction=&theirFaction; oursFaction.enemy=&theirFaction; theirFaction.enemy=0;
        owner.base.def=&creature; creature.CreatureGroup=4; owner.type=1; target.type=2; owner.flags=8;
        NGlobalConsole::GTargetingFugitiveMakeThingsEnemies=false;
        NCreatureAI::expected_owner=&owner; NCreatureAI::expected_target=&target; NCreatureAI::override_enemy=false;
    }
};
static void lists() {
    Fixture f;
    f.ours.PFaction=&f.oursFaction; f.owner.opinion=&f.opinion; f.opinion.enemy=true;
    f.ours.EnemyThings.push_back(CIntelligentPointer<const TestThing>(&f.owner));
    trace.reset(); check(!f.ours.IsEnemyOf(f.owner),"self first"); check(!trace.counts[OpinionQuery],"self bypass");
    f.ours.AllyThings.push_back(CIntelligentPointer<const TestThing>(&f.bystander));
    f.ours.EnemyThings.push_back(CIntelligentPointer<const TestThing>(&f.target));
    trace.reset(); check(f.ours.IsEnemyOf(f.target),"explicit enemy"); check(!trace.counts[OpinionQuery],"enemy bypass");
    f.ours.AllyThings.push_back(CIntelligentPointer<const TestThing>(&f.target));
    trace.reset(); check(!f.ours.IsEnemyOf(f.target),"ally before enemy"); check(!trace.counts[OpinionQuery],"ally bypass");
}
static int village_cases() {
    int cases=0;
    for(int mask=0;mask<512;++mask) for(int group=3;group<=5;++group) for(int retain=0;retain<2;++retain) {
        Fixture f;
        bool hasMember=(mask&1)!=0, hasVillage=(mask&2)!=0, hasRegion=(mask&4)!=0;
        bool useCrimes=(mask&8)!=0, hostile=(mask&16)!=0, console=(mask&32)!=0;
        bool supervised=(mask&64)!=0, hasDef=(mask&128)!=0, fallback=(mask&256)!=0;
        f.owner.member=hasMember?&f.member:0; f.member.village=hasVillage?&f.village:0;
        f.world.region.def=hasRegion?&f.region:0; f.region.UseCrimes=useCrimes;
        f.village.hostile=hostile; NGlobalConsole::GTargetingFugitiveMakeThingsEnemies=console;
        f.owner.supervised=supervised; f.owner.base.def=hasDef?&f.creature:0; f.creature.CreatureGroup=group;
        f.owner.attacker=fallback?&f.target:0;
        f.region.references=f.creature.references=retain;
        bool world=hasMember&&hasVillage, holds=world&&hasRegion;
        bool enforce=holds&&useCrimes, byCrime=enforce&&hostile&&console;
        bool lookup=enforce&&!hostile&&!supervised, excluded=lookup&&(!hasDef||group!=4);
        trace.reset();
        check(f.ours.IsEnemyOf(f.target)==(byCrime||(!excluded&&fallback)),"village decision");
        check(trace.counts[OpinionQuery]==1 && trace.counts[MemberQuery]==1,"hero component queries");
        check(trace.counts[LookupVillage]==int(hasMember) && trace.counts[WorldMap]==2*int(world),"world/village selection");
        check(trace.counts[LookupRegion]==int(world) && trace.counts[LoadedRegion]==int(world),"region lookup order inputs");
        check(trace.counts[Supervision]==int(enforce&&!hostile) && trace.counts[LookupDef]==int(lookup),"crime lookup gating");
        check(trace.counts[LastAttacker]==int(!byCrime&&!excluded),"early return and last attacker");
        check(f.creature.references==retain && f.region.references==retain,"all reference counts restored");
        check(f.creature.deleted==int(lookup&&hasDef&&!retain) && f.region.deleted==int(holds&&!retain),"zero reference virtual deletions");
        if (f.creature.deleted&&f.region.deleted) check(trace.drops[0]==CreatureDrop&&trace.drops[1]==RegionDrop,"nested release order");
        ++cases;
    }
    return cases;
}
static int opinion_faction_cases() {
    int cases=0;
    for (int mask=0;mask<256;++mask) for(int op=0;op<3;++op) for(int ctl=0;ctl<3;++ctl) for(int types=0;types<3;++types) {
        Fixture f;
        bool flagged=(mask&1)!=0,hero=(mask&2)!=0,attacker=(mask&4)!=0;
        bool ourFaction=(mask&8)!=0,theirFaction=(mask&16)!=0,factionEnemy=(mask&32)!=0;
        bool overrideEnemy=(mask&64)!=0,member=(mask&128)!=0;
        f.owner.flags=flagged?0x18:0x10; f.target.type=hero?2:3; f.owner.type=types;
        f.owner.member=member?&f.member:0; f.member.village=0;
        f.owner.opinion=op?&f.opinion:0; f.opinion.enemy=op==2;
        f.owner.control=ctl?&f.control:0; f.control.active=ctl==2;
        f.owner.attacker=attacker?&f.target:&f.bystander;
        f.ours.PFaction=ourFaction?&f.oursFaction:0; f.theirs.PFaction=theirFaction?&f.theirFaction:0;
        f.oursFaction.enemy=factionEnemy?&f.theirFaction:&f.oursFaction;
        NCreatureAI::override_enemy=overrideEnemy;
        bool special=flagged&&hero, byOpinion=special&&op==2&&ctl!=2;
        bool byAttacker=special&&attacker&&op!=1;
        bool useFaction=!byOpinion&&!byAttacker&&ourFaction;
        bool enemyFactions=useFaction&&theirFaction&&factionEnemy;
        bool aiOverride=enemyFactions&&types==1;
        trace.reset();
        check(f.ours.IsEnemyOf(f.target)==(byOpinion||byAttacker||(enemyFactions&&!(aiOverride&&overrideEnemy))),"opinion/faction decision");
        check(trace.counts[OpinionQuery]==int(flagged) && trace.counts[MemberQuery]==int(special),"type masks");
        check(trace.counts[ControlQuery]==int(special&&op==2) && trace.counts[ControlAnswer]==int(special&&op==2&&ctl!=0),"control lookup and active gate");
        check(trace.counts[LastAttacker]==int(special&&!byOpinion),"attacker read gate");
        check(trace.counts[OpinionAnswer]==int(special&&op!=0)+int(special&&!byOpinion&&attacker&&op!=0),"independent opinion reads");
        check(trace.counts[EnemyQuery]==int(useFaction) && trace.counts[FactionAnswer]==int(useFaction&&theirFaction),"both faction arguments");
        check(trace.counts[OverrideAnswer]==int(aiOverride),"creature type override");
        ++cases;
    }
    return cases;
}
int main() {
    lists(); check(village_cases()==3072,"village scenario coverage");
    check(opinion_faction_cases()==6912,"opinion/faction scenario coverage");
    puts("0076cce0_TEST PASS"); return 0;
}
