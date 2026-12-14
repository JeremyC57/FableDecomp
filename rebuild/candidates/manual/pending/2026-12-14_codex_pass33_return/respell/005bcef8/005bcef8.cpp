// Leaf: ?UpdateInventoryAnimZAxis@CTCInventoryBase@NInventory@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include <math.h>

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::UpdateInventoryAnimZAxis()
{
    C2DVector stick;
    GetRightStickPosition(stick);
    if (sqrtf(stick.Y * stick.Y + stick.X * stick.X) > 0.01f)
        InventoryAnimZRotationAngleGain += (stick.Y - InventoryAnimZRotationAngleGain) * 0.1f;
    else
        InventoryAnimZRotationAngleGain = 0.0f;
}
