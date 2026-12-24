// CShopDef::GetSizeofClass() -- the size of the definition class, 208 bytes
// Leaf: ?GetSizeofClass@CShopDef@@UAEKXZ
// Name: Ego_r.pdb and FableWin.pdb; the function stands in the class table of CShopDef.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0701
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CSHOPDEF_IMPLICIT_DTOR
#include "engine/CShopDef.h"

unsigned long CShopDef::GetSizeofClass()
{
    return sizeof(CShopDef);
}
