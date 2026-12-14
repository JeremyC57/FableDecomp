// Leaf: ?SetPDef@CTCInventoryBase@NInventory@@IAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONCREATE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CGameDefinitionManager.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::SetPDef(long index)
{
    GlobalDefIndex = index;
    GetDefinitionManager().GetDef(index, &PDef);
}
