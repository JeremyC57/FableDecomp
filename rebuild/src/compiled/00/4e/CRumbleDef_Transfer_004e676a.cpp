// CRumbleDef::Transfer(CPersistContext& context) -- the two tables, by quake strength and by quake length
// Leaf: ?Transfer@CRumbleDef@@UAEXAAVCPersistContext@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004E676A, 33 bytes.
// Slot 18 of the class table 0x0124273C. Callees: the two TransferMap instances 0x004E678B and 0x004E6A26.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRUMBLEDEF_MAPS
#define FABLE_RETAIL_CRUMBLEDEF_VIRTUALS
#include "fable_string.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
#include "engine/CPersistContext.h"
#include "engine/CRumbleDef.h"
#pragma optimize("s", on)

void CRumbleDef::Transfer(CPersistContext& context)
{
    context.TransferMap(QuakeIntensities);
    context.TransferMap(QuakeDurations);
}
