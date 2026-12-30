// CSmashableDef::Transfer(CPersistContext& context) -- the three members in the order of the class
// Leaf: ?Transfer@CSmashableDef@@UAEXAAVCPersistContext@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004522C6, 46 bytes.
// Slot 18 of the class table 0x01231F7C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSMASHABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSMASHABLEDEF_MEMBER_TYPES
#include "fable_string.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistContext.h"
#include "engine/CSmashableDef.h"
#pragma optimize("s", on)

void CSmashableDef::Transfer(CPersistContext& context)
{
    context.Transfer(Smashable);
    context.Transfer(ReplacementObject);
    context.Transfer(SmashParticleEmitter);
}
