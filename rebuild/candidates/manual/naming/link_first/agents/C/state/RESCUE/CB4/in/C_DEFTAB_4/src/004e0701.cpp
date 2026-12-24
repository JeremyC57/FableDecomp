// CShopDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CShopDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0701.
// Name: slot 20 of the class table 0x01241F9C; Ego_r.pdb 0x0050BD26, FableWin.pdb 0x01BA75CA.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CShopDef.h"
#pragma optimize("s", on)

unsigned long CShopDef::GetSizeofClass()
{
    return sizeof(CShopDef);
}
