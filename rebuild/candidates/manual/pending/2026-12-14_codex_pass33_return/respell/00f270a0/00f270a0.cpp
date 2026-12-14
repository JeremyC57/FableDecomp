// Leaf: ?GetSizeofClass@CHeroSoulsCreatureDef@@UAEKXZ
// Flags: /O2 /Oy /W3
// Slot 20 of the 25-entry CHeroSoulsCreatureDef table, called through CDefClassBase.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN
#include "engine/CHeroSoulsCreatureDef.h"

unsigned long CHeroSoulsCreatureDef::GetSizeofClass()
{
    return sizeof(CHeroSoulsCreatureDef);
}
