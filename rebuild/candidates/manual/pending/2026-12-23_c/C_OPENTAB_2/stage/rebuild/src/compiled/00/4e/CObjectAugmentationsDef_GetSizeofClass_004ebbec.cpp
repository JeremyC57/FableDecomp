// CObjectAugmentationsDef::GetSizeofClass() -- the size of the definition class
// Leaf: ?GetSizeofClass@CObjectAugmentationsDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBBEC, 6 bytes, slot 20 of the class table 0x01243974 (RTTI .?AVCObjectAugmentationsDef@@). Name: Ego_r.pdb and FableWin.pdb.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#include "fable_string.h"
#include "engine/CObjectAugmentationsDef.h"
#pragma optimize("s", on)

unsigned long CObjectAugmentationsDef::GetSizeofClass()
{
    return sizeof(CObjectAugmentationsDef);
}
