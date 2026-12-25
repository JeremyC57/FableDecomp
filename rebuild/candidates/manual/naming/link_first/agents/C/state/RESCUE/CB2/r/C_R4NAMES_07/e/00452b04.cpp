// public: virtual void __thiscall CHairCardDef::Transfer(CPersistContext &)
// Leaf: ?Transfer@CHairCardDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452B04, virtual `?Transfer@CHairCardDef@@UAEXAAVCPersistContext@@@Z` (Ego_r).
// Callees: CPersistContext::Transfer<long> 0x00431102 (namepass TR2).
// Layout: engine/CHairCardDef.h (HairObject +0x28). The generated header declares no members, so the body stays the
//   equivalent free __fastcall (this in ecx, the context on the stack).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CHAIRCARDDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CHairCardDef.h"

void CHairCardDef::Transfer(CPersistContext& context)
{
    context.Transfer(HairObject);
}
