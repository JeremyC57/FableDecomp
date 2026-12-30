// Leaf: ?Alloc@CExplosionDef@@SIPAVCDefClassBase@@XZ

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEXPLOSIONDEF_ALLOC_ONE
#define FABLE_RETAIL_CEXPLOSIONDEF_RTTI_DECLS
#define FABLE_RETAIL_CEXPLOSIONDEF_VIRTUAL_DECLS
#include "engine/CExplosionDef.h"
#pragma optimize("s", on)
CDefClassBase* __fastcall CExplosionDef::Alloc()
{
    return new CExplosionDef;
}
