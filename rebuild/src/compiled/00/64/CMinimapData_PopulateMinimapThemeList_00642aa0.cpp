// 00642aa0 CMinimapData::PopulateMinimapThemeList
// Flags: default
// Leaf: ?PopulateMinimapThemeList@CMinimapData@@QAEXABVCWorldMap@@J@Z
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_C3DCOORDI_CTOR_WEATHER_PASS29
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_CLIPTO_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_MINIMAP_COORD_COPY_PASS31
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_EDGES
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_CENTRE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CLIPTO
#define FABLE_RETAIL_CWORLDMAP_COORDCONVERT
#define FABLE_RETAIL_CENGINETHEMEDEF
#define FABLE_RETAIL_CMINIMAPDATA_PEEKDEFS
#define FABLE_RETAIL_CMAP
#define FABLE_RETAIL_CMAP_WORLDACCESSORS
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_C2DBOXI_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMap.h"
#include "engine/CEngineThemeDef.h"
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CMinimapData.h"
#include "engine/C3DCoordI.h"


void CMinimapData::PopulateMinimapThemeList(const CWorldMap& worldMap, long mapIndex)
{
    long themeType = 0;
    long themeStr = 0;
    C3DVector themePos(0, 0, 0);
    C3DVector tempPos(0, 0, 0);
    CDefPointer<const CEngineThemeDef> themeDef;
    C2DCoordI pos(0, 0);
    const C2DExtentsI& mapSize = GetMinimapExtents();
    MinimapTheme eType;
    for (pos.Y = 0; pos.Y < mapSize.Y; ++pos.Y) {
        for (pos.X = 0; pos.X < mapSize.X; ++pos.X) {
            tempPos.Initialise((float)pos.X, (float)pos.Y, 0);
            themePos = worldMap.ConvertLocalCoordsToWorldMapCoords(mapIndex, tempPos);
            themeType = worldMap.GetStrongestEngineThemeAt(themePos, themeStr);
            PeekDefinitionManager().GetDef(themeType, &themeDef);
            switch (themeDef->MinimapTheme) {
            case MINIMAP_THEME_TYPE_GRASS: eType = MinimapTheme_Grass; break;
            case MINIMAP_THEME_TYPE_WATER: eType = MinimapTheme_Water; break;
            case MINIMAP_THEME_TYPE_SNOW: eType = MinimapTheme_Snow; break;
            case MINIMAP_THEME_TYPE_CLIFF: eType = MinimapTheme_Cliff; break;
            case MINIMAP_THEME_TYPE_EARTH: eType = MinimapTheme_Earth; break;
            case MINIMAP_THEME_TYPE_FOLIAGE: eType = MinimapTheme_Foliage; break;
            case MINIMAP_THEME_TYPE_WOOD: eType = MinimapTheme_Wood; break;
            default: eType = MinimapTheme_None; break;
            }
            SetMinimapThemeValue(pos, eType);
        }
    }
    std::vector<CThingBuilding*> buildingList;
    C2DCoordI clipMapOrigin(worldMap.PeekMap(mapIndex).GetWorldPosition());
    C2DExtentsI clipMapSize(worldMap.PeekMap(mapIndex).GetWorldSizeX(),
                            worldMap.PeekMap(mapIndex).GetWorldSizeY());
    C2DBoxI clipBox(clipMapOrigin, clipMapSize);
    CMainGameComponent::Get()->GetWorld().PeekThingSearchTools().GetAllThings<CThingBuilding, std::vector<CThingBuilding*>, CThingFilter_OverlappingArea>(CThingFilter_OverlappingArea(clipBox), buildingList);
    std::vector<CThingBuilding*>::iterator bit;
    CThingBuilding* pBuilding = 0;
    C3DVector fPos(0, 0, 0);
    C3DCoordI iPos(0, 0, 0);
    float fRad = 0;
    long iRad = 0;
    for (bit = buildingList.begin(); bit != buildingList.end(); ++bit) {
        pBuilding = *bit;
        if (pBuilding->GetPhysicsTC()) {
            pBuilding->GetPhysicsTC()->GetBoundingInfo(fPos, fRad);
            iPos.Initialise((long)fPos.X, (long)fPos.Y, (long)fPos.Z);
            iRad = (long)fRad;
            C2DBoxI iBox(iPos, iRad);
            iBox.ClipTo(clipBox);
            C2DCoordI iBoxTLWorld = iBox.GetTLPos();
            C2DCoordI iBoxBRWorld = iBox.GetBRPos();
            C2DCoordI iBoxTLMap = worldMap.ConvertWorldMapCoordsToLocalCoords(mapIndex, iBoxTLWorld);
            C2DCoordI iBoxBRMap = worldMap.ConvertWorldMapCoordsToLocalCoords(mapIndex, iBoxBRWorld);
            long xMin = iBoxTLMap.X;
            long yMin = iBoxTLMap.Y;
            long xMax = iBoxBRMap.X;
            long yMax = iBoxBRMap.Y;
            long x = 0, y = 0;
            C3DCoordI coord(0, 0, 0);
            C2DCoordI buildingPos(0, 0);
            for (y = yMin; y < yMax; ++y) {
                for (x = xMin; x < xMax; ++x) {
                    coord.Initialise(x, y, 0);
                    C3DVector worldPos = worldMap.ConvertLocalCoordsToWorldMapCoords(mapIndex, coord.ToC3DCoordF());
                    worldPos.Z = worldMap.GetGroundSizeZAt(worldPos);
                    C3DVector To, From;
                    To.Initialise(worldPos.X, worldPos.Y, worldPos.Z);
                    From.Initialise(worldPos.X, worldPos.Y, worldPos.Z + 100.0f);
                    coord.Initialise(x, y, 0);
                    CMeshIntersectionData data;
                    CPhysicsMeshObject object = pBuilding->GetPhysicsTC()->GetPhysicsMeshObject();
                    if (object.GetPointIntersectionFromTo(From, To, data)) {
                        buildingPos.Initialise(coord.X, coord.Y);
                        SetMinimapThemeValue(buildingPos, MinimapTheme_Building);
                    }
                }
            }
        }
    }
}