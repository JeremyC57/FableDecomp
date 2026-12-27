// CCameraModeDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CCameraModeDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045655E.
// Name: slot 20 of the class table 0x01233B7C; Ego_r.pdb 0x0045CA6D, FableWin.pdb 0x01938CA4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_ALLOC
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CCAMERAMODEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CCameraModeDef.h"
#pragma optimize("s", on)

unsigned long CCameraModeDef::GetSizeofClass()
{
    return sizeof(CCameraModeDef);
}
