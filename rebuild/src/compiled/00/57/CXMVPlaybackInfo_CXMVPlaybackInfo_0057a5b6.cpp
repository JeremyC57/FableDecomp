// CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault() -- a death fails the quest again
// Leaf: ?ResetWhetherToFailQuestOnDeathToDefault@CTCHeroStats@@QAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0057A5B6, 8 bytes.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_RESETDEATHDEFAULTS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"

void CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault()
{
    FailQuestOnDeath = true;
}
