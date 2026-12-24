// CObjectAugmentationsDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CObjectAugmentationsDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBBEC.
// Name: slot 20 of the class table 0x01243974; Ego_r.pdb 0x00468AE1, FableWin.pdb 0x01BA4CDA.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CObjectAugmentationsDef.h"
#pragma optimize("s", on)

unsigned long CObjectAugmentationsDef::GetSizeofClass()
{
    return sizeof(CObjectAugmentationsDef);
}
