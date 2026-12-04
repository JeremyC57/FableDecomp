// Leaf: ?Copy@CCoopSpiritDef@@UAEXPBVCDefClassBase@@@Z
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCoopSpiritDef.h"
#pragma optimize("s", on)

void CCoopSpiritDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CCoopSpiritDef*>(other);
}