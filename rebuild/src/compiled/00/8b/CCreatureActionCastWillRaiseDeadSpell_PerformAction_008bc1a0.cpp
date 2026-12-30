// CCreatureAction_CastWillRaiseDeadSpell::PerformAction() -- raise an undead soldier: collect the valid positions within
//   3 m of the caster (NCreatureHiding::GetValidPositions), keep those outside the caster's radius + 0.3, pick one at
//   random, create CREATURE_OK_UNDEAD_SOLDIER_SWORD there for the caster's player (FACTION_HERO, the undead-servant brain,
//   full health = Health, the appearance seed), start its rise-up action and publish it through PUndeadFollower
// Leaf: ?PerformAction@CCreatureAction_CastWillRaiseDeadSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BC1A0, 1083 bytes, virtual PerformAction (vtable 0x0127D41C), plain `ret`.
// Shape: `long i < positions.size()` (retail's unsigned jb / je on a signed index); the delta is a C3DVector with X and Y only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHMODIFIERS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SETNEWBRAIN
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKTHINGSEARCHTOOLS
#define FABLE_RETAIL_DAMAGE_ACTION_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CBrainDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCRandomAppearanceMorph.h"
#include "engine/GFRandom.h"
#include "engine/NCreatureHiding.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_RiseUp.h"

// vector<long>::reserve 0x00660684 and its _M_allocate_and_copy 0x00660213 are size code in Fable.exe, this unit is speed code: the text of the shared
// header as explicit specialisations, compiled here in size mode and visible, so that VC7.1 sees that the vector is not kept.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> template<> inline long* vector<long>::_M_allocate_and_copy<long*>(size_type n, long* first, long* last)   // 0x00660213
{
    long* result = this->_M_end_of_storage.allocate(n);
    __copy_trivial(first, last, result);
    return result;
}
template<> inline void vector<long>::reserve(size_type n)
{
    if (capacity() < n) {
        const size_type old_size = size();
        long* tmp;
        if (this->_M_start) {
            tmp = _M_allocate_and_copy(n, this->_M_start, this->_M_finish);
            _M_clear();
        } else {
            tmp = this->_M_end_of_storage.allocate(n);
        }
        _M_set(tmp, tmp + old_size, tmp + n);
    }
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

// No shared header has this class; members of Ego_r.pdb.
class CCreatureAction_CastWillRaiseDeadSpell : public CCombatActionBase {
public:
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
private:
    CIntelligentPointer<CThing>* PUndeadFollower;        // +0x114
    long Health;                                         // +0x118
    unsigned long AppearanceSeed;                        // +0x11C
};

void CCreatureAction_CastWillRaiseDeadSpell::PerformAction()
{
    std::vector<C3DVector> positions;
    NCreatureHiding::GetValidPositions(positions, GetWorldMap(), PeekThingSearchTools(), PCreature->GetPos(), 3.0f, false, 0);
    std::vector<long> valid;
    valid.reserve(positions.size());
    for (long i = 0; i < positions.size(); ++i) {
        const C3DVector& pos = positions[i];
        const C3DVector& creaturePos = PCreature->GetPos();
        C3DVector delta;
        delta.X = pos.X - creaturePos.X;
        delta.Y = pos.Y - creaturePos.Y;
        float radius = PCreature->GetPhysicsTC()->GetRadius() + 0.3f;
        if (delta.GetSquaredMagnitude2D() >= radius * radius)
            valid.push_back(i);
    }
    if (!valid.empty()) {
        long index = valid[GFRandom(valid.size(), GetWorld().GetWorldSeed())];
        CGameDefinitionManager& defs = CGameDefinitionManager::Get();
        long defIndex = defs.GetDefGlobalIndexFromName("CREATURE_OK_UNDEAD_SOLDIER_SWORD");
        CThingAICreature* creature = CThingAICreature::Create(defIndex, positions[index], PCreature->GetPlayerNumber(),
                                                              CThingAICreatureInit(0, 0, false, "", "", true));
        CTCEnemy* enemy;
        creature->GetTC(&enemy);
        enemy->SetFaction("FACTION_HERO");
        CDefPointer<const CBrainDef> brain(NULL_DEF);
        defs.GetDef(defs.GetDefGlobalIndexFromName("BRAIN_PLAYER_UNDEAD_SERVANT"), &brain);
        creature->SetNewBrain(brain);
        creature->SetMaxHealth((float)Health, false);
        creature->ModifyHealth((float)Health, true);
        CTCRandomAppearanceMorph* morph;
        if (creature->GetTC(TCI_APPEARANCE_MORPH, &morph))
            morph->SetAppearanceSeed(AppearanceSeed);
        creature->SetCurrentAction(CCreatureAction_RiseUp(*creature));
        *PUndeadFollower = CIntelligentPointer<CThing>(creature);
    }
}
