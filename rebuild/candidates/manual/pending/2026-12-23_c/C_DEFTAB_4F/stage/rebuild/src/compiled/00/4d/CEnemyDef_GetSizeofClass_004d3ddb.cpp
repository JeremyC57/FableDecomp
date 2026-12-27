// CEnemyDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CEnemyDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3DDB.
// Name: slot 20 of the class table 0x0123B3F4; FableWin.pdb 0x01BA63D8 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENEMYDEF
#define FABLE_RETAIL_CENEMYDEF_ALLOC
#define FABLE_RETAIL_CENEMYDEF_COPY_DECLS
#define FABLE_RETAIL_CENEMYDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CENEMYDEF_TRANSFER_DECL
#include "fable_string.h"
#include "engine/CEnemyDef.h"
#pragma optimize("s", on)

unsigned long CEnemyDef::GetSizeofClass()
{
    return sizeof(CEnemyDef);
}
