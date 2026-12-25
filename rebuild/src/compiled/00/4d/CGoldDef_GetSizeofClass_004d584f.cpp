// CGoldDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CGoldDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D584F.
// Name: slot 20 of the class table 0x0123D2EC; FableWin.pdb 0x01BB4AC2 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGOLDDEF
#define FABLE_RETAIL_CGOLDDEF_ALLOC
#define FABLE_RETAIL_CGOLDDEF_COPY_DECLS
#define FABLE_RETAIL_CGOLDDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CGOLDDEF_TRANSFER_DECL
#include "fable_string.h"
#include "engine/CGoldDef.h"
#pragma optimize("s", on)

unsigned long CGoldDef::GetSizeofClass()
{
    return sizeof(CGoldDef);
}
