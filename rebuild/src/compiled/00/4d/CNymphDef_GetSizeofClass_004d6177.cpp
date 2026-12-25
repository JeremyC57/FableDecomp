// CNymphDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CNymphDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D6177.
// Name: slot 20 of the class table 0x0123DE3C; FableWin.pdb 0x01BBDCAB (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CNYMPHDEF_ALLOC
#define FABLE_RETAIL_CNYMPHDEF_DEF_VIRTUALS
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#include "fable_string.h"
#include "engine/CNymphDef.h"
#pragma optimize("s", on)

unsigned long CNymphDef::GetSizeofClass()
{
    return sizeof(CNymphDef);
}
