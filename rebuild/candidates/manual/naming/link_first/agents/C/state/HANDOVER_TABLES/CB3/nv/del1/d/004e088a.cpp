// CExperienceDef::GetSizeofClass() -- the size of the definition class, 80 bytes
// Leaf: ?GetSizeofClass@CExperienceDef@@UAEKXZ
// Name: FableWin.pdb (one PDB); the function stands in the class table of CExperienceDef.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E088A
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#include "engine/CExperienceDef.h"
#pragma optimize("s", on)
unsigned long CExperienceDef::GetSizeofClass()
{
    return sizeof(CExperienceDef);
}
