#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
#define FABLE_RETAIL_CFLAMMABLEDEF_RTTI_DECLS
#define FABLE_RETAIL_CFLAMMABLEDEF_CTOR
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR
#include "engine/CFlammableDef.h"
typedef char hp38_a[sizeof(CFlammableDef)]; typedef char hp38_b[sizeof(CFireEffectCreationSet)];
static_assert(sizeof(CFlammableDef) == 76, "CFlammableDef sizeof = retail GetSizeofClass 0x004E2865");
static_assert(__builtin_offsetof(CFlammableDef, EffectCreationSet) == 0x38, "EffectCreationSet +0x38");
static_assert(sizeof(CFireEffectCreationSet) == 0x14, "CFireEffectCreationSet");
