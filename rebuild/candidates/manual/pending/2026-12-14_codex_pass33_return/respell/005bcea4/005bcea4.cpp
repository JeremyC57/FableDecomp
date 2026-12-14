// Leaf: ?UpdateInventoryAnimXAxis@CTCInventoryBase@NInventory@@QAEXXZ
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
void NInventory::CTCInventoryBase::UpdateInventoryAnimXAxis()
{
    C2DVector stick;
    GetRightStickPosition(stick);
    if (sqrtf(stick.X * stick.X + stick.Y * stick.Y) > 0.01f)
        InventoryAnimXRotationAngleGain += (stick.X - InventoryAnimXRotationAngleGain) * 0.1f;
    else
        InventoryAnimXRotationAngleGain = 0.0f;
}
