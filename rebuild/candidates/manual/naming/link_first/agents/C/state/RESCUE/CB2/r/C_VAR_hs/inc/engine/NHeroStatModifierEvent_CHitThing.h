#ifndef FABLE_ENGINE_NHEROSTATMODIFIEREVENT_CHITTHING_H
#define FABLE_ENGINE_NHEROSTATMODIFIEREVENT_CHITTHING_H
// Original classes/signatures: both PDB type records in evidence/00839940.
#include "engine/EHeroExperienceStatCategory.h"
class CTCHeroStats;class CCreatureStatsDef;
namespace NHeroStatModifierEvent {
class CBase {public:
#ifndef FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS   // both PDBs mark CBase's default constructor compiler-generated: undeclared under the switch
CBase();
#endif
~CBase(){}virtual void ModifyHeroStats(CTCHeroStats&)const=0;};
class CHitThing:public CBase {public:
 CHitThing(const CCreatureStatsDef&);
 virtual void ModifyHeroStats(CTCHeroStats&)const;
 void SetAsUnarmed(bool value){Unarmed=value;}
 void SetStatToIncrement(EHeroExperienceStatCategory stat){StatToIncrement=stat;}
 void SetStatIncrementAmount(float amount){IncrementAmount=amount;}
private:
 const CCreatureStatsDef& StatsDefOfHitThing;
 bool Unarmed;EHeroExperienceStatCategory StatToIncrement;bool DoStatIncrement;float IncrementAmount;
};
}
// Layout: native event ctor/store offsets +4/+8/+c/+10/+14; original PDB ref member belongs to CHitThing, not its base.
FABLE_STATIC_ASSERT_AT(20, sizeof(NHeroStatModifierEvent::CBase)==4);
FABLE_STATIC_ASSERT_AT(21, sizeof(NHeroStatModifierEvent::CHitThing)==0x18);
#ifdef FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS
// Opt-in (account C, 2026-12-26, rows 0x00811470, 0x008115A0, 0x008F5BF0 and 0x008F5C20), off by default: the two other events of the family. Ego_r.pdb and
// FableWin.pdb: 8 bytes, one private reference at +0x04, a written constructor and ModifyHeroStats; the destructor is compiler-generated (undeclared).
// Class tables in Fable.exe, one slot each: CBase 0x0127232C (_purecall), CKnockedThingUnconscious 0x01272334, CKilledThing 0x0127233C.
namespace NHeroStatModifierEvent {
class CKnockedThingUnconscious : public CBase {
public:
    CKnockedThingUnconscious(const CCreatureStatsDef& stats_def) : StatsDefOfUnconsciousThing(stats_def) { }
    virtual void ModifyHeroStats(CTCHeroStats& hero_stats) const;        // slot 0, 0x008F5BF0
private:
    const CCreatureStatsDef& StatsDefOfUnconsciousThing;                 // +0x04
};
class CKilledThing : public CBase {
public:
    CKilledThing(const CCreatureStatsDef& stats_def) : StatsDefOfKilledThing(stats_def) { }
    virtual void ModifyHeroStats(CTCHeroStats& hero_stats) const;        // slot 0, 0x008F5C20
private:
    const CCreatureStatsDef& StatsDefOfKilledThing;                      // +0x04
};
}
FABLE_STATIC_ASSERT_AT(34, sizeof(NHeroStatModifierEvent::CKnockedThingUnconscious) == 8);
FABLE_STATIC_ASSERT_AT(35, sizeof(NHeroStatModifierEvent::CKilledThing) == 8);
#endif
#endif
