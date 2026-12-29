// Leaf: ?GetSizeofClass@CSoundDef@@UAEKXZ
// Size mode: 0x00458454 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CSOUNDDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CSoundDef.h"
unsigned long CSoundDef::GetSizeofClass()
{
    return 132;
}
// Flatten route (flatten_pilot v4, NF324): CSoundDef_GetSizeofClass -> CSoundDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CSoundDef.h opt-in FABLE_RETAIL_CSOUNDDEF_RTTI_DECLS (preamble of CMainGameComponent_InitSound_00417a58.cpp).
