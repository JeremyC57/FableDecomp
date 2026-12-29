// Test for 0x008F5C50 NHeroStatModifierEvent::CHitThing::ModifyHeroStats(CTCHeroStats&) const: the function under test comes from the object of its row, here it is
// only declared. AddTrainableStatExperience and SetMorality are recorders; the search in the component map (LowerBound) is the one in the object of the row.
#include <stdio.h>
#include <string.h>
#include "rebuild_abi.h"
#include "engine/NHeroStatModifierEvent_CHitThing.h"
struct SComponent { long Kind; void* Component; };                          // an entry of the component map: std::pair<ETCInterfaceType, CTCBase*>
class CThing { public: unsigned char _pad00[0x20]; unsigned long m_tcMask[8]; unsigned char _pad40[4]; SComponent* First; SComponent* Last; SComponent* End; };
class CTCHeroExperience { public: void AddTrainableStatExperience(EHeroExperienceStatCategory stat, long amount); };
class CTCHeroStats { public: void* __vftable; CThing* ParentThing; unsigned char _pad08[0x20]; long Morality; void SetMorality(long morality); };
class CCreatureStatsDef { public: unsigned char _pad[0x2c]; long MoralityForPunch; long MoralityForWeaponHit; };
struct SHitThing { void* Table; const CCreatureStatsDef* StatsDefOfHitThing; bool Unarmed; long StatToIncrement; bool DoStatIncrement; float IncrementAmount; };   // the members of CHitThing, which are private there
static int g_exp, g_set, g_bad; static long g_stat, g_amount, g_morality; static void* g_expThis; static void* g_setThis;
void CTCHeroExperience::AddTrainableStatExperience(EHeroExperienceStatCategory stat, long amount) { ++g_exp; g_expThis = this; g_stat = stat; g_amount = amount; }
void CTCHeroStats::SetMorality(long morality) { ++g_set; g_setThis = this; g_morality = morality; }
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); ++g_bad; } } while (0)
int main()
{
    static CThing thing; static CTCHeroStats stats; static CCreatureStatsDef def;
    static long experience, other;
    static SComponent entries[4] = { { 0x04, &other }, { 0x68, &experience }, { 0x70, 0 }, { 0, &other } };      // the last one is what stands behind the end
    thing.First = entries; thing.Last = entries + 3; thing.End = entries + 4;
    thing.m_tcMask[0x68 >> 5] = 3UL << (0x68 & 31);                               // the kinds 0x68 and 0x69
    stats.ParentThing = &thing; stats.Morality = 1000;
    def.MoralityForPunch = -5; def.MoralityForWeaponHit = -70;
    SHitThing data = { 0, &def, true, 2, true, 12.75f };
    const NHeroStatModifierEvent::CHitThing& hit = *(const NHeroStatModifierEvent::CHitThing*)&data;
    CHECK(sizeof(SHitThing) == sizeof(NHeroStatModifierEvent::CHitThing));
    hit.NHeroStatModifierEvent::CHitThing::ModifyHeroStats(stats);
    CHECK(g_exp == 1 && g_expThis == &experience && g_stat == 2 && g_amount == 12);
    CHECK(g_set == 1 && g_setThis == &stats && g_morality == 995);
    data.Unarmed = false; data.DoStatIncrement = false;                     // no experience; the hit was with a weapon
    hit.NHeroStatModifierEvent::CHitThing::ModifyHeroStats(stats);
    CHECK(g_exp == 1 && g_set == 2 && g_morality == 930);
    data.DoStatIncrement = true; entries[1].Kind = 0x69;                    // no entry of the kind, the search ends on a greater one: the entry at the end is taken, as in the retail code
    hit.NHeroStatModifierEvent::CHitThing::ModifyHeroStats(stats);
    CHECK(g_exp == 2 && g_expThis == &other && g_set == 3);
    data.DoStatIncrement = false; thing.m_tcMask[0x68 >> 5] = ~(3UL << (0x68 & 31)); thing.First = thing.Last = 0;   // the thing has no such component: no search
    hit.NHeroStatModifierEvent::CHitThing::ModifyHeroStats(stats);
    CHECK(g_exp == 2 && g_set == 4 && g_morality == 930);
    CHECK(stats.Morality == 1000 && data.StatToIncrement == 2);
    puts(g_bad ? "008f5c50_TEST FAIL" : "008f5c50_TEST PASS");
    return g_bad != 0;
}
