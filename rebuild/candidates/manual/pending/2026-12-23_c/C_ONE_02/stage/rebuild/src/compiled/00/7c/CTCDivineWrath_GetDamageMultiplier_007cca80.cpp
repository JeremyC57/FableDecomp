// CTCMultiStrike::GetPerHitDamageMultiplier() const -- the def's multiplier for the spell level
// Leaf: ?GetPerHitDamageMultiplier@CTCMultiStrike@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CCA80.
#define FABLE_RETAIL_CTCMULTISTRIKE_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCMULTISTRIKE_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCMultiStrike.h"
#include "engine/CSpecialAbilitiesMultiStrikeDef.h"

float CTCMultiStrike::GetPerHitDamageMultiplier() const
{
    return PDef->PerHitDamagerMultiplier[SpellLevel];
}
