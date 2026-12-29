// NInventory::CTCInventoryBase::UpdateMenuDisplayList(std::vector<long>& list, long pos, long max) -- empty in retail
// Leaf: ?UpdateMenuDisplayList@CTCInventoryBase@NInventory@@QAEXAAV?$vector@JV?$allocator@J@std@@@std@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC58C, `ret 0Ch`. Callers: CTCInventoryExperience::ProcessInventoryInputUp 0x0056EC8C and ..Down 0x0056ECCB.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::UpdateMenuDisplayList(std::vector<long>&, long, long)
{
}
