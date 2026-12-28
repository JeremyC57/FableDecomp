#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_SQUARE_PAREN
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CENGINEMAP_PEEKNORMAL
#define FABLE_RETAIL_CENGINEMAP_PEEK_BODIES
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GETMAPXY
#define FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CENGINEMAP_PEEKWATER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEFCLASSINDEX
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_PEEKTHEME
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_RELEASE_INDEX_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#define FABLE_RETAIL_MAP_WATER_TYPE_PASS29
#define FABLE_RETAIL_CENGINEMAP_PEEKWATERHEIGHT
#include "fable_string.h"
#include "engine/CDebugManager.h"
#include "engine/EWaterType.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CEngineMap.h"
#include "engine/CEngineWorldMap.h"
#include "engine/CIDrawMap.h"
#include "engine/GFFloatToLongFloor.h"
#include "engine/CDefinitionManager.h"
#include "engine/CEngineLandscapeRenderer.h"

namespace NEngineInternal { extern const CDefinitionManager* GPDefinitionManager; }

C3DVector CEngineMap::PeekMapNormal(long x, long y) const
{
    float left = PeekLandscapeHeight(x - 1, y);
    float right = PeekLandscapeHeight(x + 1, y);
    float down = PeekLandscapeHeight(x, y - 1);
    float up = PeekLandscapeHeight(x, y + 1);
    C2DVector dx(left - right, 2.0f);
    C2DVector dy(down - up, 2.0f);
    dx.Normalise();
    dy.Normalise();
    C3DVector normal(dx.X, dy.X, dx.Y * dy.Y);
    normal.Normalise();
    return normal;
}

C3DVector CEngineMap::PeekInterpolatedMapNormal(float xp, float yp) const
{
    long int_xp = GFFloatToLongFloor(xp);
    long int_yp = GFFloatToLongFloor(yp);
    float frac_x = xp - int_xp;
    float frac_y = yp - int_yp;
    C3DVector normal00 = PeekMapNormal(int_xp, int_yp);
    C3DVector normal10 = PeekMapNormal(int_xp + 1, int_yp);
    C3DVector normal01 = PeekMapNormal(int_xp, int_yp + 1);
    C3DVector normal11 = PeekMapNormal(int_xp + 1, int_yp + 1);
    C3DVector normal = normal00 * ((1.0f - frac_x) * (1.0f - frac_y)) + normal10 * (frac_x * (1.0f - frac_y)) + normal01 * ((1.0f - frac_x) * frac_y) + normal11 * (frac_x * frac_y);
    normal.Normalise();
    return normal;
}

bool CEngineMap::PeekHasWater(const long mapx, const long mapy) const
{
    long t0 = PeekThemeId(mapx, mapy, 0);
    if (t0 > 0) {
        t0 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t0);
        bool has_water = NEngineInternal::GPLandscapeRenderer->PeekTheme(t0).WaterType != WATER_TYPE_NULL;
        long t1 = PeekThemeId(mapx, mapy, 1);
        if (t1 > 0) {
            t1 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t1);
            has_water |= NEngineInternal::GPLandscapeRenderer->PeekTheme(t1).WaterType != WATER_TYPE_NULL;
            long t2 = PeekThemeId(mapx, mapy, 2);
            if (t2 > 0) {
                t2 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t2);
                has_water |= NEngineInternal::GPLandscapeRenderer->PeekTheme(t2).WaterType != WATER_TYPE_NULL;
            }
        }
        return has_water && PeekWaterDepth(mapx, mapy) > 0.001f;
    }
    return false;
}

bool CEngineMap::PeekHasWaterFast(const long mapx, const long mapy) const
{
    long t0 = PeekThemeId(mapx, mapy, 0);
    if (t0 > 0) {
        if (NEngineInternal::GPLandscapeRenderer->PeekTheme(NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t0)).WaterType != WATER_TYPE_NULL)
            return true;
        long t1 = PeekThemeId(mapx, mapy, 1);
        if (t1 > 0) {
            if (NEngineInternal::GPLandscapeRenderer->PeekTheme(NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t1)).WaterType != WATER_TYPE_NULL)
                return true;
            long t2 = PeekThemeId(mapx, mapy, 2);
            if (t2 > 0) {
                if (NEngineInternal::GPLandscapeRenderer->PeekTheme(NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t2)).WaterType != WATER_TYPE_NULL)
                    return true;
            }
        }
    }
    return false;
}

EWaterType CEngineMap::PeekWaterType(const long mapx, const long mapy) const
{
    EWaterType water_type = WATER_TYPE_NULL;
    long theme0 = PeekThemeId(mapx, mapy, 0);
    long theme1 = PeekThemeId(mapx, mapy, 1);
    long theme2 = PeekThemeId(mapx, mapy, 2);
    theme0 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme0);
    theme1 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme1);
    theme2 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme2);
    if (NEngineInternal::GPLandscapeRenderer->PeekTheme(theme0).WaterType != WATER_TYPE_NULL)
        water_type = NEngineInternal::GPLandscapeRenderer->PeekTheme(theme0).WaterType;
    if (theme1 && NEngineInternal::GPLandscapeRenderer->PeekTheme(theme1).WaterType != WATER_TYPE_NULL) {
        if (water_type == WATER_TYPE_NULL || water_type == WATER_TYPE_DUMMY_SHORE_POINT)
            water_type = NEngineInternal::GPLandscapeRenderer->PeekTheme(theme1).WaterType;
        if (theme2 && NEngineInternal::GPLandscapeRenderer->PeekTheme(theme2).WaterType != WATER_TYPE_NULL)
            if (water_type == WATER_TYPE_NULL || water_type == WATER_TYPE_DUMMY_SHORE_POINT)
                water_type = NEngineInternal::GPLandscapeRenderer->PeekTheme(theme2).WaterType;
    }
    return water_type;
}

float CEngineMap::PeekInterpolatedWaterHeight(const long mapx, const long mapy, const long distance_to_look) const
{
    long min_i = mapx - distance_to_look;
    long min_j = mapy - distance_to_look;
    long max_i = mapx + distance_to_look;
    long max_j = mapy + distance_to_look;
    if (!PeekHasWater(mapx, mapy)) {
        bool found = false;
        for (long i = min_i; i <= max_i && !found; ++i) {
            for (long j = min_j; j <= max_j && !found; ++j) {
                if (PeekHasWaterFast(i, j)) {
                    min_i = i - distance_to_look;
                    min_j = j - distance_to_look;
                    max_i = i + distance_to_look;
                    max_j = j + distance_to_look;
                    found = true;
                }
            }
        }
        if (!found)
            return 0.0f;
    }
    float total_water_depth = 0.0f;
    float points_with_water = 0.0f;
    for (long i = min_i; i <= max_i; ++i) {
        for (long j = min_j; j <= max_j; ++j) {
            float water_depth = PeekWaterDepth(i, j);
            if (water_depth > 0.001f) {
                total_water_depth += PeekLandscapeHeight(i, j) + water_depth;
                points_with_water += 1.0f;
            }
        }
    }
    return points_with_water > 0.0f ? total_water_depth / points_with_water : 0.0f;
}

float CEngineMap::PeekWaterHeight(long x, long y) const
{
    float depth = PeekWaterDepth(x, y);
    return depth > 0.001f ? PeekLandscapeHeight(x, y) + depth : 0.0f;
}

float CEngineMap::PeekInterpolatedWaterDepth(long x, long y, long radius) const
{
    long minX = x - radius;
    long minY = y - radius;
    long maxX = x + radius;
    long maxY = y + radius;
    if (!PeekHasWaterFast(x, y)) {
        bool found = false;
        for (long i = minX; i <= maxX && !found; ++i) {
            for (long j = minY; j <= maxY && !found; ++j) {
                if (PeekHasWaterFast(i, j)) {
                    minX = i - radius;
                    minY = j - radius;
                    maxX = i + radius;
                    maxY = j + radius;
                    found = true;
                }
            }
        }
        if (!found)
            return 0.0f;
    }
    float total = 0.0f;
    float count = 0.0f;
    for (long i = minX; i <= maxX; ++i) {
        for (long j = minY; j <= maxY; ++j) {
            float depth = PeekWaterDepth(i, j);
            if (depth > 0.001f) {
                total += depth;
                count += 1.0f;
            }
        }
    }
    return count > 0.0f ? total / count : 0.0f;
}

float CEngineMap::PeekWaterDepth(long x, long y) const
{
    long theme0 = PeekThemeId(x, y, 0);
    if (theme0 > 0) {
        long index0 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme0);
        unsigned char blend0 = PeekThemeBlend(x, y, 0);
        float depth = (blend0 * NEngineInternal::GPLandscapeRenderer->PeekTheme(index0).WaterHeight) * (1.0f / 255.0f);
        long theme1 = PeekThemeId(x, y, 1);
        if (theme1 > 0) {
            long index1 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme1);
            unsigned char blend1 = PeekThemeBlend(x, y, 1);
            depth += (blend1 * NEngineInternal::GPLandscapeRenderer->PeekTheme(index1).WaterHeight) * (1.0f / 255.0f);
            long theme2 = PeekThemeId(x, y, 2);
            if (theme2 > 0) {
                long index2 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme2);
                unsigned char blend2 = 255 - blend1 - blend0;
                depth += (blend2 * NEngineInternal::GPLandscapeRenderer->PeekTheme(index2).WaterHeight) * (1.0f / 255.0f);
            }
        }
        return depth;
    }
    return 0.0f;
}
