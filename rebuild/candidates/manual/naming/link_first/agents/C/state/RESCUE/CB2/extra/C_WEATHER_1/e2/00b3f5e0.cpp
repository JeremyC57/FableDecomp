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
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CENGINEMAP_PEEKWATER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEFCLASSINDEX
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_PEEKTHEME
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINEMAP_PEEKWATERHEIGHT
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

C3DVector CEngineMap::PeekMapNormal(long xp, long yp) const
{
    float height_left = PeekLandscapeHeight(xp - 1, yp);
    float height_right = PeekLandscapeHeight(xp + 1, yp);
    float height_top = PeekLandscapeHeight(xp, yp - 1);
    float height_bottom = PeekLandscapeHeight(xp, yp + 1);
    C2DVector normal_comp_hor(height_left - height_right, 2.0f);
    C2DVector normal_comp_ver(height_top - height_bottom, 2.0f);
    normal_comp_hor.Normalise();
    normal_comp_ver.Normalise();
    C3DVector normal(normal_comp_hor.X, normal_comp_ver.X, normal_comp_hor.Y * normal_comp_ver.Y);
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

float CEngineMap::PeekWaterHeight(const long mapx, const long mapy) const
{
    const float water_depth = PeekWaterDepth(mapx, mapy);
    return water_depth > 0.001f ? PeekLandscapeHeight(mapx, mapy) + water_depth : 0.0f;
}

float CEngineMap::PeekInterpolatedWaterDepth(const long mapx, const long mapy, const long distance_to_look) const
{
    long min_i = mapx - distance_to_look;
    long min_j = mapy - distance_to_look;
    long max_i = mapx + distance_to_look;
    long max_j = mapy + distance_to_look;
    if (!PeekHasWaterFast(mapx, mapy)) {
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
                total_water_depth += water_depth;
                points_with_water += 1.0f;
            }
        }
    }
    return points_with_water > 0.0f ? total_water_depth / points_with_water : 0.0f;
}

float CEngineMap::PeekWaterDepth(const long mapx, const long mapy) const
{
    long t0 = PeekThemeId(mapx, mapy, 0);
    if (t0 > 0) {
        t0 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t0);
        unsigned char b0 = PeekThemeBlend(mapx, mapy, 0);
        float water_depth = (b0 * NEngineInternal::GPLandscapeRenderer->PeekTheme(t0).WaterHeight) * (1.0f / 255.0f);
        long t1 = PeekThemeId(mapx, mapy, 1);
        if (t1 > 0) {
            t1 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t1);
            unsigned char b1 = PeekThemeBlend(mapx, mapy, 1);
            water_depth += (b1 * NEngineInternal::GPLandscapeRenderer->PeekTheme(t1).WaterHeight) * (1.0f / 255.0f);
            long t2 = PeekThemeId(mapx, mapy, 2);
            if (t2 > 0) {
                t2 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(t2);
                unsigned char b2 = 255 - b1 - b0;
                water_depth += (b2 * NEngineInternal::GPLandscapeRenderer->PeekTheme(t2).WaterHeight) * (1.0f / 255.0f);
            }
        }
        return water_depth;
    }
    return 0.0f;
}
