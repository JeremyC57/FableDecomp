// CObjectAugmentationsDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CObjectAugmentationsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC526, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004EBBA3.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x01243974 (RTTI .?AVCObjectAugmentationsDef@@).
// Constructor, destructor 0x004ECAFD and deleting destructor 0x004ECAE1 are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_COBJECTAUGMENTATIONSDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#include "engine/CObjectAugmentationsDef.h"

CDefClassBase* FABLE_FASTCALL CObjectAugmentationsDef::Alloc()
{
    return new CObjectAugmentationsDef;
}
