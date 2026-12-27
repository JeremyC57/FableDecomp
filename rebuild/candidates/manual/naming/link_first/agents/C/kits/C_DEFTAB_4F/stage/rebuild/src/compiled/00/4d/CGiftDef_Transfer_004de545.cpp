// CGiftDef::Transfer(CPersistContext& context) -- persist Type and IsWeddingRing
// Leaf: ?Transfer@CGiftDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE545.
// Name: slot 18 of the class table 0x0123B8B4; Ego_r.pdb 0x004F8F56, FableWin.pdb 0x01BA89D7.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGIFTDEF_ALLOC
#define FABLE_RETAIL_CGIFTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CGIFTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CGiftDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CGiftDef::Transfer(CPersistContext& context)
{
    context.Transfer(Type);
    context.Transfer(IsWeddingRing);
}
