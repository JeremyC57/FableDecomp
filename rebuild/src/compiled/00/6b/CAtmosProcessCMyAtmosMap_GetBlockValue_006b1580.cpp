// CAtmosProcess::CMyAtmosMap::GetBlockValue(const C2DCoordI& block) -- the sound theme of the block; 0 without a game or while the map's sound themes are off
// Leaf: ?GetBlockValue@CMyAtmosMap@CAtmosProcess@@UAEJABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B1580, 50 bytes; class table 0x0125D47C slot 0.
// Callees: CWorld slot 12 GetWorldMap (twice), CWorldMap::GetSoundThemeAtBlock 0x0063A6E0 (tail jump).
// Shape: the second map is a named local; without it the argument is pushed before the virtual call.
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
long CAtmosProcess::CMyAtmosMap::GetBlockValue(const C2DCoordI& block)
{
    if (CMainGameComponent::Get()) {
        if (!CMainGameComponent::Get()->GetWorld().GetWorldMap().GetSoundThemesDisabled()) {
            const CWorldMap& map = CMainGameComponent::Get()->GetWorld().GetWorldMap();
            return map.GetSoundThemeAtBlock(block);
        }
    }
    return 0;
}
