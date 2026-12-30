// CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon() -- the compiler's own destructor: PAmmo (+0xb0) and PRangedWeapon (+0xa8), then the base by tail call
// Leaf: ??1CCreatureAction_HeroLoadRangedWeapon@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078AB20, length 33 bytes. No class table is stored: retail declares no destructor.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase @ 0x00693EF0.
// DestroyOne is scaffolding: it makes the compiler write the destructor out, is never called and has no external name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS
#include "engine/CCreatureAction_HeroLoadRangedWeapon.h"

namespace {
void DestroyOne(CCreatureAction_HeroLoadRangedWeapon* action)
{
    action->CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon();
}
}
