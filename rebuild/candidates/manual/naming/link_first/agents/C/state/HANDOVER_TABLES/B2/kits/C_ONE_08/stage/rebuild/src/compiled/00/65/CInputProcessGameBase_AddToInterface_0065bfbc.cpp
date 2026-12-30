// CTCVillage::SetStanceToHero(EVillageStanceToHero) -- keeps the stance and lets the enemy status follow
// Leaf: ?SetStanceToHero@CTCVillage@@QAEXW4EVillageStanceToHero@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065BFBC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS
#define FABLE_RETAIL_CTCVILLAGE_SETSTANCETOHERO_ONE
#include "engine/CTCVillage.h"

void CTCVillage::SetStanceToHero(EVillageStanceToHero stance)
{
    StanceToHero = stance;
    SetEnemyToHeroStatus();
}
