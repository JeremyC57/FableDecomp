// CCombatAbilityBlockingData::operator=(const CCombatAbilityBlockingData&) -- the memberwise assignment: the base, the block angle, two flags, the set of weapon classes and the weapon class
// Leaf: ??4CCombatAbilityBlockingData@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461BB7, 55 bytes, thiscall, `ret 4`, returns this.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CCombatAbilityBlockingData.h"

namespace {
void AssignOne(CCombatAbilityBlockingData& to, const CCombatAbilityBlockingData& from) { to = from; }
}
