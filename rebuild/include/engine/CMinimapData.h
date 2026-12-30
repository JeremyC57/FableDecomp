#if defined(FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31) && !defined(FABLE_ENGINE_CMINIMAPDATA_PASS31_H)
#define FABLE_ENGINE_CMINIMAPDATA_PASS31_H
#include "engine/C2DExtentsI.h"
#include "engine/C2DCoordI.h"
#include "engine/CSurface.h"
#include "engine/CTexture.h"
#include "engine/CRGBColour.h"
#include "engine/CMainGameComponent.h"
#include "stlport/fable_containers.h"
class CWorldMap;
// Both donor class records agree on access and member order. Retail ctor 00642A30
// writes the 12-byte STLport vectors at +8 and +0x30.
class CMinimapData {
public:
    enum MinimapTheme {
        MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth,
        MinimapTheme_Wood, MinimapTheme_Snow, MinimapTheme_Cliff,
        MinimapTheme_Water, MinimapTheme_Foliage, MinimapTheme_Building,
        MinimapTheme_MaxThemes
    };
#ifdef FABLE_RETAIL_CMINIMAPDATA_CTOR_DECL
    // Opt-in (row 0x00642A30): ??0CMinimapData@@QAE@XZ, public. Declaration only: no layout change.
    CMinimapData();                                                     // 0x00642A30
#endif
#ifdef FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
    // NE2 opt-in (rows 0x0043E390 / 0x00642A60): Ego_r.pdb / FableWin.pdb ??1CMinimapData@@QAE@XZ, out of line in retail at 0x00642A60 (called by
    // the ??_G 0x0043E390 and vector<CMinimapData>::_M_insert_overflow 0x0082CD80). Declaration only, no layout change.
    ~CMinimapData();                                                    // 0x00642A60
#endif
    const C2DExtentsI& GetMinimapExtents() const { return MinimapExtents; }
#ifdef FABLE_RETAIL_MINIMAP_GRID_FIXTURE_PASS31
    // Both donor PUBLICs and the native minimap builder provide these accessors.
    void SetMinimapExtents(const C2DExtentsI& size);
    MinimapTheme GetMinimapThemeValue(const C2DCoordI& pos) const;
#endif
    void PopulateMinimapThemeList(const CWorldMap& worldMap, long mapIndex);
    const CGameDefinitionManager& PeekDefinitionManager() const {
        return CMainGameComponent::Get()->PeekDefinitionManager();
    }
    void SetMinimapThemeValue(const C2DCoordI& pos, MinimapTheme theme) {
        const C2DExtentsI size(GetMinimapExtents());
        long index = size.X * pos.Y + pos.X;
        MinimapThemeList[index] = theme;
    }
private:
    C2DExtentsI MinimapExtents;
    std::vector<MinimapTheme> MinimapThemeList;
    CSurface MinimapSurface;
    CTexture MinimapTexture;
    unsigned long MaxMinimapThemeColours;
    std::vector<CRGBColour> ColourMinimapTheme;
};
FABLE_STATIC_ASSERT_AT(49, sizeof(CMinimapData) == 0x3c);
#endif
