// CTCEnemy::RemoveEnemyThing(const CThing* enemy) -- forget a thing as an explicit enemy; for the hero, also clear the hero-is-an-enemy opinion of this creature
// Leaf: ?RemoveEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076CC00, 210 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020, CTCCreatureOpinionOfHero::IsHeroOpinionEnemy 0x006827A0 and
//    SetHeroOpinionEnemy 0x006815D0, std::find over the list 0x0076D6F0, the constructor, SetPItem and destructor of CBaseIntelligentPointer 0x00A01B10
//    0x00A01B90 0x00A01C10, list<CIntelligentPointer<const CThing> >::remove 0x0076D7B0.
// Shape: the two presence tests are named locals of nested blocks; the pointer for the removal is a local of its own block, set after its construction.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_CTCENEMY_REMOVEENEMYTHING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SETHEROOPINIONENEMY
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCCreatureOpinionOfHero.h"
namespace std {
template <class _InputIter, class _Tp> _InputIter __fastcall find(_InputIter first, _InputIter last, const _Tp& value);   // 0x0076D6F0
}

void CTCEnemy::RemoveEnemyThing(const CThing* enemy)
{
    if (enemy) {
        bool isHero = enemy->HasTC(TCI_HERO_OPINION_DEED_LOG);
        if (isHero) {
            bool hasOpinion = ParentThing.HasTC(TCI_CREATURE_OPINION_OF_HERO);
            if (hasOpinion) {
                CTCCreatureOpinionOfHero* opinion = (CTCCreatureOpinionOfHero*)&(ParentThing.GetTC(TCI_CREATURE_OPINION_OF_HERO));
                if (opinion->IsHeroOpinionEnemy()) {
                    if (std::find(EnemyThings.begin(), EnemyThings.end(), enemy)._M_node != EnemyThings._M_node._M_data)
                        opinion->SetHeroOpinionEnemy(false);
                }
            }
        }
    }
    {
        CIntelligentPointer<const CThing> thing;
        thing.Set(enemy);
        EnemyThings.remove(thing);
    }
}
