// Leaf: ?Transfer@CTextureReplacementDef@@UAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#include "engine/CTextureReplacementDef.h"

void CTextureReplacementDef::Transfer(CPersistContext& ctx) { ctx.TransferVector(Entries); }
