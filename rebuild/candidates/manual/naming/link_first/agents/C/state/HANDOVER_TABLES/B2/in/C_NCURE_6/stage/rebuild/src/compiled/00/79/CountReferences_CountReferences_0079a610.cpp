// CTCSummonSpell::GetResetCreatureManaCost() const -- the mana cost of resetting the summoned creature, from the spell's definition
// Leaf: ?GetResetCreatureManaCost@CTCSummonSpell@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079A610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSUMMONSPELL
#define FABLE_RETAIL_CTCSUMMONSPELL_MINION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CSpecialAbilitiesSummonSpellDef.h"
#include "engine/CTCSummonSpell.h"

long CTCSummonSpell::GetResetCreatureManaCost() const
{
    return PDef->ResetCreatureManaCost;
}
