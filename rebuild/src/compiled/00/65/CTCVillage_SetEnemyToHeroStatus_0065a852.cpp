// CTCVillage::SetEnemyToHeroStatus() -- the hero becomes an enemy of the village's enemy component while the village is hostile and the hero is alive; else the hero is taken from its enemies
// Leaf: ?SetEnemyToHeroStatus@CTCVillage@@AAEXXZ
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
// Inline-budget: FABLE_FORCEINLINE on CThing::GetTC, by the rule for these header helpers (EXTRA_RULES: Fable.exe has no copy of its own); measured alone: with plain inline the function has 111 bytes, not 156.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS
#define FABLE_RETAIL_CTCENEMY_ADDENEMYTHING
#define FABLE_RETAIL_CTCENEMY_REMOVEENEMYTHING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCVillage.h"
template<class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // IS_THING_ALIVE<const CThing*> 0x00436380

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
void CTCVillage::SetEnemyToHeroStatus()
{
    CTCEnemy* enemy;
    ParentThing->GetTC(TCI_ENEMY, &enemy);
    if (StanceToHero == VILLAGE_STANCE_HOSTILE) {
        CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE<const CThing*>(hero))
            enemy->AddEnemyThing(hero);
    } else {
        enemy->RemoveEnemyThing(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)   // the inline and template copies are compiled in the mode of the command line, as their homes
#endif
