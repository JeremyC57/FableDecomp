// public: virtual unsigned long __thiscall CCameraModeDef::GetSizeofClass(void)
// Leaf: ?GetSizeofClass@CCameraModeDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045655E.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CCAMERAMODEDEF_DEF_VIRTUALS
#include "engine/CCameraModeDef.h"

unsigned long CCameraModeDef::GetSizeofClass()
{
    return 0xd8;
}
