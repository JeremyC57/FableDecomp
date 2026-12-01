// probe (wfn2 WN2A): can engine/CTCInventoryExperience.h serve the PDB self ?ProcessButtonXHeld@CTCInventoryExperience@@UAEXXZ
// and the base call ?ProcessButtonXHeld@CTCInventoryBase@NInventory@@UAEXXZ?
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::ProcessButtonXHeld()
{
    NInventory::CTCInventoryBase::ProcessButtonXHeld();
}
