// Leaf: ?StatGetTypeName@CCoopSpiritDef@@SI?AVCCharString@@XZ
#define FABLE_RETAIL_CCOOPSPIRITDEF_DEFINE_STAT_NAME
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCoopSpiritDef.h"

CCharString FABLE_FASTCALL CCoopSpiritDef::StatGetTypeName()
{
    return CCharString("CCoopSpiritDef", -1);
}