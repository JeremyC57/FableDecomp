// CAppearanceModifierDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CAppearanceModifierDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004546D5.
// Name: slot 20 of the class table 0x012330DC; FableWin.pdb 0x019378CC (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAppearanceModifierDef.h"
#pragma optimize("s", on)

unsigned long CAppearanceModifierDef::GetSizeofClass()
{
    return sizeof(CAppearanceModifierDef);
}
