// CShopDef::GetSizeofClass() -- the size of the definition class
// Leaf: ?GetSizeofClass@CShopDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0701, 6 bytes, slot 20 of the class table 0x01241F9C (RTTI .?AVCShopDef@@). Name: Ego_r.pdb and FableWin.pdb.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CShopDef.h"
#pragma optimize("s", on)

unsigned long CShopDef::GetSizeofClass()
{
    return sizeof(CShopDef);
}
