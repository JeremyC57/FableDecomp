// CAtmosProcess::CMyAtmosMap::GetBlockHeight(const C2DCoordI& block) -- the height of the ground at the block; 0 without a game or while the map's sound themes are off
// Leaf: ?GetBlockHeight@CMyAtmosMap@CAtmosProcess@@UAEMABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B15C0, 62 bytes; class table 0x0125D47C slot 1.
// Callees: CWorld slot 12 GetWorldMap (twice), CWorldMap::GetGroundSizeZAtBlock 0x0063A660.
// Shape: the map and the height are named locals; Fable.exe calls and does not jump.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_FINDMAXZINCELL
#define FABLE_RETAIL_CWORLDMAP_SOUNDTHEMEATBLOCK
#define FABLE_RETAIL_CWORLDMAP_THEMEFACENORMAL
#define FABLE_RETAIL_CWORLDMAP_GETSOUNDTHEMESDISABLED
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAtmosProcess.h"
float CAtmosProcess::CMyAtmosMap::GetBlockHeight(const C2DCoordI& block)
{
    if (CMainGameComponent::Get()) {
        if (!CMainGameComponent::Get()->GetWorld().GetWorldMap().GetSoundThemesDisabled()) {
            const CWorldMap& map = CMainGameComponent::Get()->GetWorld().GetWorldMap();
            float height = map.GetGroundSizeZAtBlock(block);
            return height;
        }
    }
    return 0.0f;
}
