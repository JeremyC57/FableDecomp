// CWorldMap::AllocateMapThingUID(long map) -- a new thing UID from the given map: GetMap(map).AllocateMapThingUID()
// Leaf: ?AllocateMapThingUID@CWorldMap@@QAE_KJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FB330, 20 bytes: mov edx,[esp+4] ; mov eax,[ecx] ; push edx ; call [eax+48h] ; mov ecx,eax ;
//   call CMap::AllocateMapThingUID ; ret 4. GetMap(long) is CWorldMap vftable slot 18 (+0x48); CMap::AllocateMapThingUID 0x0081E780 returns the
//   unsigned __int64 in edx:eax, which passes straight through.
// Name (P4A round 24, CWorldMap unit; was ?AllocateMapThingUID@CWorldMap_Methods@@QAE_KJ@Z on a stand-in derived class with a slot view): Ego_r.pdb
//   (0x004CE9A0) / FableWin.pdb (0x01C95520) ?AllocateMapThingUID@CWorldMap@@QAE_KJ@Z; the landed caller 0x0051E100 binds that spelling here.
//   Defined on the real class of engine/CWorldMap.h (FABLE_RETAIL_CWORLDMAP_ALLOCATEMAPTHINGUID), the callee from engine/CMap.h
//   (FABLE_RETAIL_CMAP_ALLOCATEMAPTHINGUID, Ego_r / FableWin ?AllocateMapThingUID@CMap@@QAE_KXZ).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_ALLOCATEMAPTHINGUID
#define FABLE_RETAIL_CMAP_ALLOCATEMAPTHINGUID
#include "engine/CWorldMap.h"
#include "engine/CMap.h"

unsigned __int64 CWorldMap::AllocateMapThingUID(long map)
{
    return GetMap(map).AllocateMapThingUID();
}
