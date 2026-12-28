// NCreatureAI::IsWillingToAttackTarget(const CThingAICreature* creature, const CThing* target) -- whether the creature is willing to attack the target: always for creature group 4, non-village-members, creatures under scripted control, summoned creatures, those without an opinion of the hero or in state group 3; a village member of a village hostile through crime needs a hero-enemy opinion first; a target opinion source that says witnesses will not attack, or a hero deed log the opinion is unwilling to attack on, says no
// Leaf: ?IsWillingToAttackTarget@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008648A0, 656 bytes incl. int3 padding, /Gr `__fastcall` (creature in
//   ecx, target in edx), plain `ret`.
// Identity: Ego_r/FableWin PDB name set `?IsWillingToAttackTarget@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@@Z`
//   (the NCreatureAI group 0x00864250..0x00864D00 of this chunk).
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) const 0x00485815 (the shared
//   body in sight, as the sibling 0x00864B30: the def stays in ebp, the target spills), CVectorMap::LowerBound const
//   0x004365B0, CTCVillageMember::GetPVillage() const 0x007EE540 (called twice), CThingAICreature::
//   CThingCreatureBase::GetProperty() const 0x00662010, CTCCreatureOpinionOfHero::IsHeroOpinionEnemy() const 0x006827A0 and
//   IsWillingToAttackHeroOnOpinion() const 0x006817F0, CTCScriptedControl::IsActionListEmpty() const 0x007122C0,
//   CTCOpinionSource::PeekWitnessWillNotAttack(const CThingAICreature*) const 0x008640C0; the def's virtual slot 1.
// Layout: CThing ThingType +0x10 (2 = creature), UsingComponents +0x20, Components +0x44, PBaseDef +0x70; CCreatureDef
//   CreatureGroup +0xAC; CTCVillage IsEnemyBecauseOfCrime +0x7C; CTCScriptedControl Locked +0x18;
//   CTCSummonableCreature HasBeenSummoned +0x10. TC interface types: 0x1F CTCScriptedControl, 0x23 CTCVillageMember,
//   0x4F CTCCreatureOpinionOfHero, 0x50 CTCOpinionSource, 0x51 CTCHeroOpinionDeedLog, 0xA0 CTCSummonableCreature.
// Shape: the sibling IsOverridingFactionEnemyOnTarget's skeleton with the answers inverted: the village block reads the
//   village member through the direct-return PeekTC before the target-type test and calls GetPVillage twice; its state
//   test is `if (state != 3) { if (!(HasTC(0x4F) && IsHeroOpinionEnemy())) return false; } else return true;` (the
//   `== 3` early return lays the return-true epilogue inline); the scripted test sets a flag; the summonable and target
//   opinion-source components through out-pointer lookups; the opinion-of-hero pointer is assigned under a second
//   HasTC(0x4F) into an otherwise unset local. Lookups are __forceinline.
// Layout (supersedes any local-model note above): engine/CTCVillage.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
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
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#define CTCVillage CTCVillageDonor
#include "engine/CTCVillage.h"
#undef CTCVillage
class CThingAICreature;




class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing {
public:
    unsigned char _pad0[0x10];
    unsigned char ThingType;                                // +0x10 (2 = creature)
    unsigned char _pad11[0x20 - 0x11];
    unsigned long m_presentBits[9];                         // +0x20 UsingComponents bitset
    CInterfaceMap m_interfaces;                             // +0x44 Components
    unsigned char _pad54[0x1c];
    CDefPointer<const CThingBaseDef> PBaseDef;              // +0x70

    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE const CTCBase* PeekTC(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(key);
        const CInterfaceMap::value_type* end = map->end();
        return (it == end || type < it->first ? end : it)->second;
    }
    template <class T> FABLE_FORCEINLINE bool PeekTC(long type, const T** out) const    // out-pointer form
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31))) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (const T*)it->second;
            return true;
        }
        return false;
    }
};

class CThingCreatureBase : public CThing {
public:
    // 0x00662010 (NF115, PRIORITY q4488; was CThingAICreature::GetCurrentStateGroupType, a guess): FableWin.pdb / Ego_r.pdb
    // ?GetProperty@CThingCreatureBase@@QBEKXZ, the creature def's Property (`[this+0E0h]+0F0h`); 3 is the guard property.
    unsigned long GetProperty() const;                       // 0x00662010
};
class CThingAICreature : public CThingCreatureBase { };

class CTCScriptedControl {                                  // interface type 0x1F
public:
    unsigned char _pad0[0x18];
    bool Locked;                                            // +0x18
    bool IsActionListEmpty() const;                         // 0x007122C0
};

class CTCOpinionSource {                                    // interface type 0x50
public:
    bool PeekWitnessWillNotAttack(const CThingAICreature* witness) const;   // 0x008640C0
};

class CTCVillage : public CTCVillageDonor {
public:
};

class CTCVillageMember {                                    // interface type 0x23
public:
    CTCVillage* GetPVillage() const;                        // 0x007EE540
};

class CTCSummonableCreature {                               // interface type 0xA0
public:
    unsigned char _pad0[0x10];
    bool HasBeenSummoned;                                   // +0x10
};

class CTCCreatureOpinionOfHero {                            // interface type 0x4F
public:
    bool IsHeroOpinionEnemy() const;                        // 0x006827A0
    bool IsWillingToAttackHeroOnOpinion() const;            // 0x006817F0
};

namespace NCreatureAI {

bool __fastcall IsWillingToAttackTarget(const CThingAICreature* creature, const CThing* target)
{
    CDefPointer<const CCreatureDef> creature_def;
    if (creature->PBaseDef->GetSubDef(&creature_def) && !creature_def.IsNull() && creature_def->CreatureGroup == 4)
        return true;
    if (creature->HasTC(0x23)) {
        const CTCVillageMember* village_member = (const CTCVillageMember*)creature->PeekTC(0x23);
        if (target->ThingType == 2 && village_member->GetPVillage() && village_member->GetPVillage()->IsEnemyBecauseOfCrime) {
            if (creature->GetProperty() != 3) {
                if (!creature->HasTC(0x4f) ||
                    !((const CTCCreatureOpinionOfHero*)creature->PeekTC(0x4f))->IsHeroOpinionEnemy())
                    return false;
            } else
                return true;
        }
        bool scripted = false;
        if (creature->HasTC(0x1f)) {
            const CTCScriptedControl* scripted_control = (const CTCScriptedControl*)creature->PeekTC(0x1f);
            scripted = scripted_control->Locked || !scripted_control->IsActionListEmpty();
        }
        const CTCSummonableCreature* summonable;
        if (!scripted && !(creature->PeekTC(0xa0, &summonable) && summonable->HasBeenSummoned) &&
            creature->HasTC(0x4f) && creature->GetProperty() != 3) {
            const CTCOpinionSource* opinion_source;
            if (target->PeekTC(0x50, &opinion_source) && opinion_source->PeekWitnessWillNotAttack(creature))
                return false;
            const CTCCreatureOpinionOfHero* opinion_of_hero;
            if (creature->HasTC(0x4f))
                opinion_of_hero = (const CTCCreatureOpinionOfHero*)creature->PeekTC(0x4f);
            if (target->HasTC(0x51) && !opinion_of_hero->IsWillingToAttackHeroOnOpinion())
                return false;
        }
    }
    return true;
}

}