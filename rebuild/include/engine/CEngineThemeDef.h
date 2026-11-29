#if defined(FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31) && !defined(FABLE_ENGINE_CENGINETHEMEDEF_PASS31_H)
#define FABLE_ENGINE_CENGINETHEMEDEF_PASS31_H
#include "engine/CParentDefClassBase.h"
#include "engine/EWaterType.h"
#include "engine/EMinimapThemeType.h"
// Ego_r TPI 1520C and FableWin 156D3 agree on the parent, member names and types.
// Retail reads the theme at +0x90. Its 0x39-byte parent is followed by alignment.
class CEngineThemeDef : public CParentDefClassBase {
public:
    long BaseTexture, BackgroundTexture, CliffBaseTexture, CliffBackgroundTexture;
    long BaseBumpMap, CliffBumpMap, BaseTextureMaxSize, CliffTextureMaxSize;
    long BaseBumpMapMaxSize, CliffBumpMapMaxSize;
    float BaseTextureSelfIllumination, CliffTextureSelfIllumination, WaterHeight;
    EWaterType WaterType;
    long NoWaterThemeDef, LocalDetailGeneratorDef, GroupDef;
    float Height, MinCameraHeight, CoverValue;
    long MaterialDef;
    EMinimapThemeType MinimapTheme;
    long DestructionEffectDef, DestructionThemeDef;
    float Friction;
    bool Passable : 1;
};
FABLE_STATIC_ASSERT(offsetof(CEngineThemeDef, MinimapTheme) == 0x90);
FABLE_STATIC_ASSERT(sizeof(CEngineThemeDef) == 0xa4);
#endif
