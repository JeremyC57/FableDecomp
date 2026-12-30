#pragma optimize("s", on)
// Leaf: ?SetQuickAccessAssign@CTCInventory@@QAEX_N@Z
// CTCInventory::SetQuickAccessAssign(bool assign) -- enters/leaves quick-access assign mode; the mode only switches on while the highlighted item can be quick-assigned
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581A14, length 26 bytes.
// Callee: NInventory::CTCInventoryBase::GetCanItemBeQuickAssigned() 0x005BC501 (reads the base's
//         CanItemBeQuickAssigned byte +0x34).
// Ego_r PDB: ?SetQuickAccessAssign@CTCInventory@@QAEX_N@Z. EnableQuickAccessAssign (PDB +0x204)
// sits at retail +0x1cc: engine/CTCInventory.h, retail layout.
// Shape: `cond ? assign : false` is the branch-free mask (`neg al ; sbb al,al ; and eax,[esp+8]`);
// size-optimised TU (odd address).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/CTCInventory.h"

void CTCInventory::SetQuickAccessAssign(bool assign)
{
    EnableQuickAccessAssign = GetCanItemBeQuickAssigned() ? assign : false;
}
