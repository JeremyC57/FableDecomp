// CTCHeroStats::ResetDeathRecoverMarkerNameToDefault() -- the hero wakes up at the default marker again
// Leaf: ?ResetDeathRecoverMarkerNameToDefault@CTCHeroStats@@QAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0057A5A5, 17 bytes.
// 0x013B8B0C is the string DEFAULT_DEATH_RECOVERY_MARKER_NAME ("HERO_GUILD_RECOVERY_MARKER") of an unnamed namespace, initialised by 0x0121A7AD.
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
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

namespace { extern CCharString DEFAULT_DEATH_RECOVERY_MARKER_NAME; }   // 0x013B8B0C

void CTCHeroStats::ResetDeathRecoverMarkerNameToDefault()
{
    DeathRecoveryMarkerName = DEFAULT_DEATH_RECOVERY_MARKER_NAME;
}
