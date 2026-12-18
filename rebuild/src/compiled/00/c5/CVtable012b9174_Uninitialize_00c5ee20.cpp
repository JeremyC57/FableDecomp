// Leaf: ?Release@CSalOutputNull@@UAEXXZ
// Retail 0x00C5EE20. Silent output slot 2 dispatches ReleaseBuffer through slot 5.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

void CSalOutputNull::Release()
{
    ReleaseBuffer();
}
