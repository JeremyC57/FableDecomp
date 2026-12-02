// Leaf: ??0CIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@ABV012@@Z
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_ICICLE_COPY_CTOR_DECL_PASS30
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h"

namespace NCreatureMode {
CModeIceTrollGroundSmashIcicleAssault::CIcicleData::CIcicleData(const CIcicleData& other)
    : PEffect(other.PEffect), PTrap(other.PTrap), EffectTimer(other.EffectTimer),
      TrapTimer(other.TrapTimer), Position(other.Position)
{
}
}
