// Leaf: ?IsBlockable@CCreatureAction_CastStrengthMultiStrikeProper@@UBE_NXZ
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKEPROPER_VIRTUAL_MODEL
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
class CAnimationEntry;
#include "engine/CCreatureAction_CastStrengthMultiStrikeProper.h"


bool CCreatureAction_CastStrengthMultiStrikeProper::IsBlockable() const
{
    return false;
}
