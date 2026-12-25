// Leaf: ??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z
// Leaf: ??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z
// CLevelLoader::CLevelLoader(void* a, void* b, void* c) -- the loader base constructed with (0, 0xFA00, 0.1f) (0x00A44740), this class's vtable (0x0125D9B0), the list sentinel at +0x14 allocated (one 0x10-byte node linked to itself, malloc @ 0x00BFEA0E) and the three arguments stored at +0x18 / +0x1c / +0x20
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C26B0, length 78 bytes.
// Callees: 0x00A44740 (the base constructor; the chunk label is propagated), malloc @ 0x00BFEA0E. Shape: `this` in esi, the sentinel linked to itself before it is stored, `ret 0Ch`.
// Naming (N3 S1_SIG3): Ego_r + FableWin ??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z: the three references are kept as their addresses.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS
#define FABLE_RETAIL_CLEVELLOADER_CTOR
#include "fable_string.h"
#include "engine/CLevelLoader.h"
template <> std::list<CCountedPointer<CLevelLoader::CObject> >::~list();   // 0x006C2D20

CLevelLoader::CLevelLoader(CThingManager& thing_manager, CWorldMap& world_map, CWorld& world)
    : CSuspendableProcessMicrothread(false, 64000, 0.1f)
    , ThingManager(&thing_manager)
    , WorldMap(&world_map)
    , World(&world)
{
}
