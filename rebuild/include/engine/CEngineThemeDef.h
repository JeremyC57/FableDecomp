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
#ifdef FABLE_RETAIL_CENGINETHEMEDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x00462AE9 CEngineThemeDef::Alloc): the static allocator ?Alloc@CEngineThemeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CENGINETHEMEDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x00462AE9 CEngineThemeDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CEngineThemeDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CEngineThemeDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CEngineThemeDef@@UAEXAAVCPersistContext@@@Z 0x0045979B (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CEngineThemeDef@@UAEXPBVCDefClassBase@@@Z 0x004629F6 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CEngineThemeDef@@UAEKXZ 0x00459795 (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(23, offsetof(CEngineThemeDef, MinimapTheme) == 0x90);
FABLE_STATIC_ASSERT_AT(24, sizeof(CEngineThemeDef) == 0xa4);
#endif
