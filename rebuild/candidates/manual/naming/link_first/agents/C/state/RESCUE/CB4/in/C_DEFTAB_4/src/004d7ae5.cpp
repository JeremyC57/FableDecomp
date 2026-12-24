// CReadableDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CReadableDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D7AE5.
// Name: slot 20 of the class table 0x0123E9F4; FableWin.pdb 0x01B98B7C (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREADABLEDEF_ALLOC
#define FABLE_RETAIL_CREADABLEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#include "fable_string.h"
#include "engine/CReadableDef.h"
#pragma optimize("s", on)

unsigned long CReadableDef::GetSizeofClass()
{
    return sizeof(CReadableDef);
}
