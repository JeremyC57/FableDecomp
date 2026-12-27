// CHairCardDef::Transfer(CPersistContext& context) -- persist HairObject
// Leaf: ?Transfer@CHairCardDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452B04.
// Name: slot 18 of the class table 0x0123241C; Ego_r.pdb 0x00457A8D, FableWin.pdb 0x0194C2A7.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CHAIRCARDDEF_ALLOC
#define FABLE_RETAIL_CHAIRCARDDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHAIRCARDDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CHairCardDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CHairCardDef::Transfer(CPersistContext& context)
{
    context.Transfer(HairObject);
}
