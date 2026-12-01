#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ABILITYLIST
#define FABLE_RETAIL_CTCCOMBAT_FRAMEUPDATE
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
struct HP38OverrideProbe : CTCBase { void FrameUpdateHP38Control() override; };
typedef char hp38_sz[sizeof(CTCCombat)];
static_assert(sizeof(CTCCombat) == 0x98, "sz");
