// CThing::GetWorld() -- the current world, read from the current thing manager (PCurrentThingManager->World, +0x24)
// Leaf: ?GetWorld@CThing@@IAEAAVCWorld@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7AA0, 9 bytes: `mov eax,[0x013B8A1C] ; mov eax,[eax+24h] ; ret` (same bytes as its const twin
//   PeekWorld 0x004C7AB0).
// Self respell (agent BEH29, 2026-12-06): was the stand-in free function ?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ over a local CThingManager pad
//   model (catalog _global::GetWorld). Ego_r.pdb 0x004C9640 + FableWin.pdb ?GetWorld@CThing@@IAEAAVCWorld@@XZ (protected), directly before
//   ?PeekWorld@CThing@@IBEABVCWorld@@XZ 0x004C9650: the donor order of retail 0x004C7AA0 / 0x004C7AB0 (the landed twin), after GetSampleBank /
//   PeekSampleBank (0x004C9620 / 0x004C9630 -> retail 0x004C7A80 / 0x004C7A90). The binders 0x00663C40 and the landed CThing.h callers already
//   relocate to this spelling. Declared in engine/CThing.h (protected); the thing manager's World reference +0x24 through engine/CThingManager.h
//   (FABLE_RETAIL_CTHINGMANAGER_GETWORLD, FableWin.pdb ?GetWorld@CThingManager@@QAEAAVCWorld@@XZ, inline in retail), the twin's recipe.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_GETWORLD
#include "engine/CThing.h"
#include "engine/CThingManager.h"

CWorld& CThing::GetWorld()
{
    return GetPCurrentThingManager()->GetWorld();
}
