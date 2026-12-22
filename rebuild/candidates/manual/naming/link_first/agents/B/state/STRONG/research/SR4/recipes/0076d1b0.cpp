// Leaf: ?AddEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SETHEROOPINIONENEMY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTCENEMY_ADDENEMYTHING
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "stlport/fable_algorithm.h"

void CTCEnemy::AddEnemyThing(const CThing* enemy)
{
    std::list<CIntelligentPointer<const CThing> >::iterator end = EnemyThings.end();
    if (std::find(EnemyThings.begin(), end, enemy) == end) {
        EnemyThings.push_back(CIntelligentPointer<const CThing>(enemy));
        if (enemy->HasTC(TCI_HERO_OPINION_DEED_LOG)) {
            CTCCreatureOpinionOfHero* opinion;
            if (ParentThing->GetTC(TCI_CREATURE_OPINION_OF_HERO, &opinion))
                opinion->SetHeroOpinionEnemy(true);
        }
    }
}
