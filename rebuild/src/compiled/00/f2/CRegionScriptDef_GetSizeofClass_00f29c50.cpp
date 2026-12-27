// CRegionScriptDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CRegionScriptDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29C50, 6 bytes.
// Name: FableWin.pdb 0x03B732D0 (one PDB). Slot 20 of the class table 0x012FB630.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CRegionScriptDef.h"

unsigned long CRegionScriptDef::GetSizeofClass()
{
    return sizeof(CRegionScriptDef);
}
