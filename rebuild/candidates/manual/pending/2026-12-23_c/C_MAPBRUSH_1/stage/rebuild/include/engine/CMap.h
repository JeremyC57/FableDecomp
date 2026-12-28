#ifndef FABLE_ENGINE_CMAP_H
#define FABLE_ENGINE_CMAP_H
// (chunk 2055 overlay: nested opt-in FABLE_RETAIL_CMAP_LOADFROMFILE added in two places; default text unchanged.)
#include "engine/CBaseClassNonCopyable.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DCoordI.h"
#ifdef FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "boost/scoped_ptr.h"
#include "engine/CCachedVolumes.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#endif

#ifndef FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP
#endif
#include "engine/CIDrawMap.h"
#ifdef FABLE_RETAIL_CMAP_CLASS
// Opt-in (class tables, 0x0127252C and 0x01272524): the class with its virtual functions, constructors, destructor and typed members, from
// Ego_r.pdb; the slots are those of Fable.exe and the same. The containers are 4 bytes shorter each than in the PDB, so the offsets differ
// from ThemePaletteEntryList on (retail +0x1A6C, PDB +0x1A78). With FABLE_RETAIL_CMAP_THEMEPALETTE, FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26,
// FABLE_RETAIL_CIDRAWMAP_DRAW and FABLE_RETAIL_CSCRIPTEDMAPBRUSH; without FABLE_RETAIL_CMAP_HP31_DECLS.
#include "engine/C2DExtentsI.h"
#include "engine/CGameMap.h"
#include "engine/CHeightMap.h"
#include "engine/CScriptedMapBrush.h"
class CASuspendableProcess;
class CMapInit {
public:
    CMapInit();
    long WorldSizeX;                                                     // +0x00
    long WorldSizeY;                                                     // +0x04
};
#endif
class CGameDefinitionManager;class CWorld;
#ifdef FABLE_RETAIL_CMAP_THEMEPALETTE
// Nested opt-in (chunk 760, row 0x008F70F0 CMap::AddThemeDefIndexToPalette): the theme palette members typed. Ego_r.pdb
// CThemePaletteEntry {ThemeDefIndex ulong +0, ThemePaletteIndexUsed bool +4} (8 bytes); CMap ThemePaletteEntryList
// vector<CThemePaletteEntry>, GameMap scoped_ptr<CGameMap>, HeightMap scoped_ptr<CHeightMap> (Ego_r +0x1A78/+0x1A88/+0x1A8C,
// retail +0x1A6C/+0x1A78/+0x1A7C: the 12-byte STLport vector and the three 4-byte containers before it). The (index, used)
// constructor is the landed ZeroAllUnusedThemePaletteEntries 0x008F6FC0 model's entry-0 reset.
#include "stlport/fable_containers.h"
#include "boost/scoped_ptr.h"
class CGameMap;class CHeightMap;
#ifdef FABLE_RETAIL_CMAP_ENGINEACCESSORS
#include "engine/CHeightMap.h"
#endif
class CThemePaletteEntry {
public:
    CThemePaletteEntry(unsigned long themeDefIndex, bool used) : ThemeDefIndex(themeDefIndex), ThemePaletteIndexUsed(used) {}
    unsigned long ThemeDefIndex;                                         // +0x00
    bool ThemePaletteIndexUsed;                                          // +0x04
#ifdef FABLE_RETAIL_CTHEMEPALETTEENTRY_ACCESSORS
    // Chunk Q28 (row 0x008F70F0): FableWin.pdb inline accessors ?SetThemePaletteIndexUsed@CThemePaletteEntry@@QAEX_N@Z and
    // ?IsThemeUsed@CThemePaletteEntry@@QBE_NXZ (no out-of-line copy in Ego_r.pdb or Fable.exe). No layout change.
    void SetThemePaletteIndexUsed(bool used) { ThemePaletteIndexUsed = used; }
    bool IsThemeUsed() const { return ThemePaletteIndexUsed; }
#endif
#ifdef FABLE_RETAIL_CMAP_LOADFROMFILE
    // Nested opt-in (chunk 2055 scout, row 0x00821A80 CMap::LoadFromFile): FableWin.pdb ?SetThemePaletteIndexUsed@CThemePaletteEntry@@QAEX_N@Z,
    // the first COMDAT after ?LoadFromFile@CMap in FableWin (so that row is its first user); FableWin debug 10i/22b = plain /Od of
    // this text (fwsize SAME). Retail: the byte stores [entry+4] = 1 / 0 at 0x00821BE3 / 0x00821BF3 / 0x00821C80 / 0x00821CBA.
    void SetThemePaletteIndexUsed(bool used) { ThemePaletteIndexUsed = used; }
#endif
};
#endif
class CAFile;class CScriptedMapBrush;class CScriptedMapBrushInit;
#ifdef FABLE_RETAIL_CMAP_THEMESIZEZ
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CMAP_NAVIGATIONLAYER
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CMAP_ENGINETHEMEAT
// NF81 opt-in (round 7, q10951 / q10977..q10980, rows 0x0081EE60 / 0x0081EFC0 / 0x0081F090 / 0x0081F170): the paint target of the
// per-cell theme accessors. Ego_r.pdb / FableWin.pdb W4EThemePaintType (a plain enum; its enumerators are in neither name set, so these
// two are DESCRIPTIVE): 0 paints the height map's engine theme layers (CHeightMapCell +4 / +7), 1 the game map's atmos themes
// (CGameMapCell +0 / +3), as the retail bodies test `PaintType == 0` then `== 1`.
enum EThemePaintType { THEME_PAINT_ENGINE = 0, THEME_PAINT_ATMOS = 1 };
#endif
// Retail class (header wave 2026-11-03, Codex pass 12 row 0x00821010): RTTI .?AVCMap@@ : CIDrawMap@0, CBaseClassNonCopyable@4
// (ghidra_out/rtti_bases.tsv); every Ego_r.pdb data member in order (struct_layouts_egor.tsv), composites without a shared header
// opaque at retail STLport sizes; sizeof 0x1D40.
class CMap:public CIDrawMap,public CBaseClassNonCopyable {
#ifdef FABLE_RETAIL_CMAP_HP31_DECLS
    // Add-only opt-in (header agent HP31, 2026-11-30, rows 0x00827850 / 0x00827860): the CIDrawMap overrides of slots 1 and 2 of CMap's
    // retail vtable 0x0127252C (rtti-vtables-full: each address in that one slot only), Ego_r.pdb / FableWin.pdb
    // ?DrawGetHeightMapSizeX@CMap@@UBEJXZ / ?DrawGetHeightMapSizeY@CMap@@UBEJXZ (public). Declarations only: no layout change, no new slot.
public:
    virtual long DrawGetHeightMapSizeX() const;                          // 1 0x00827850
    virtual long DrawGetHeightMapSizeY() const;                          // 2 0x00827860
#endif
#ifdef FABLE_RETAIL_CMAP_CLASS
public:
    CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, long world_map_number, const C2DBoxI& area,
         CAFile& file, CASuspendableProcess* psuspendable_process);      // 0x008224E0
    CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, const C2DCoordI& world_pos,
         const CMapInit& init);                                          // 0x00820CC0
    virtual ~CMap();                                                     // slot 0 0x008278B0, 0x00820E20
    virtual long DrawGetHeightMapSizeX() const;                          // slot 1 0x00827850
    virtual long DrawGetHeightMapSizeY() const;                          // slot 2 0x00827860
    virtual C2DExtentsI DrawGetHeightMapExtents() const;                 // slot 3
    virtual float DrawGetSizeZAt(const C3DVector* pos, float scale) const;                               // slot 4
    virtual float DrawBlockGetSizeZAt(unsigned long x, unsigned long y, float scale) const;              // slot 5
    virtual long DrawGetEngineThemeAt(long x, long y, long layer) const;                                 // slot 6
    virtual unsigned char DrawGetEngineBlendAt(long x, long y, long layer) const;                        // slot 7
    virtual float DrawGetSeaLevel(float scale) const;                    // slot 8 0x00827870
#ifndef FABLE_RETAIL_CMAP_LOADFROMFILE
    void LoadFromFile(CAFile& file, CASuspendableProcess* psuspendable_process);   // 0x00821A80
#endif
protected:
    virtual void ScriptedMapBrushAddThings(const CScriptedMapBrush& brush);        // slot 10 0x00820790
    virtual void ScriptedMapBrushRemoveThings(const CScriptedMapBrush& brush);     // slot 11 0x008209C0
    virtual void ScriptedMapBrushMoveThings(const CScriptedMapBrush& brush);       // slot 12 0x00820840
    virtual void Update();                                               // slot 13 0x00820B50
    void InitHeightMap();                                                // 0x0081ED90
    void InitGameMap();                                                  // 0x0081EE00
    void InitThemePalette();                                             // 0x008F71A0
    void InitCachedVolumes();
    void Clear();                                                        // 0x0081E7E0
    class CScriptedMapBrushUpdateArea {
    public:
#ifdef FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
        CScriptedMapBrushUpdateArea(float timer, const CCharString& name) : Timer(timer), Name(name) {}
#else
        CScriptedMapBrushUpdateArea(float timer, const CCharString& name);
#endif
        float Timer;                                                     // +0x00
        CCharString Name;                                                // +0x04
    };
#endif
protected:
#if defined(FABLE_RETAIL_CMAP_CLASS)
    boost::scoped_ptr<CCachedVolumes> CachedVolumes;                     // +0x0008
    std::list<CScriptedMapBrush> ScriptedMapBrushes;                     // +0x000C
    std::vector<CScriptedMapBrushUpdateArea> ScriptedMapBrushUpdateAreas;   // +0x0010
#elif defined(FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26)
    boost::scoped_ptr<CCachedVolumes> CachedVolumes;
    unsigned char ScriptedMapBrushes[4],ScriptedMapBrushUpdateAreas[12];
    void InitCachedVolumes();
    CWorld* GetWorld() { return &World; }
public:
    long GetWorldMapNumber() const { return World.PeekWorldMap().GetMapNumberAt(WorldPos); }
protected:
#else
    unsigned char CachedVolumes[4],ScriptedMapBrushes[4],ScriptedMapBrushUpdateAreas[12];
#endif
    const CGameDefinitionManager& DefinitionManager;
    CWorld& World;
    unsigned long* WorldSeed;
    float RippleBuffer[41][41];
#ifdef FABLE_RETAIL_CMAP_THEMEPALETTE
    std::vector<CThemePaletteEntry> ThemePaletteEntryList;
    boost::scoped_ptr<CGameMap> GameMap;
    boost::scoped_ptr<CHeightMap> HeightMap;
#else
    unsigned char ThemePaletteEntryList[12],GameMap[4],HeightMap[4];
#endif
    C2DBoxI ChangedHeightAreas[20],ChangedGameAreas[20];
    long NoChangedHeightAreas,NoChangedGameAreas;
    float SeaLevel;
    long WorldSizeX,WorldSizeY,HeightMapSizeX,HeightMapSizeY,GameMapSizeX,GameMapSizeY;
    C2DCoordI WorldPos;
    unsigned long MapUID;
    unsigned __int64 ThingUIDCount;
    bool InitialisePassabilityFromThemes;
#ifdef FABLE_RETAIL_CMAP_THEMEPALETTE
    // Ego_r.pdb donor order 0x008545D0 / 0x00854600 / 0x00854630 / 0x00854760 = retail (inline) / 0x008F6F90 / 0x008F6FC0 /
    // 0x008F70F0. GetThemePaletteIndexFromThemeDefIndex is inlined at its only retail call (no out-of-line copy is bound);
    // FindUnusedThemePaletteEntryIndex is inline at its first call there and called out of line (0x008F6F90) at its second.
#ifdef FABLE_RETAIL_CMAP_THEMEPALETTE_GETINDEX_NONCONST
    // Chunk Q28 (row 0x008F70F0): Ego_r.pdb / FableWin.pdb spell it ?GetThemePaletteIndexFromThemeDefIndex@CMap@@IAEEK@Z
    // (protected, non-const, iterator over the non-const vector). Same body.
    unsigned char GetThemePaletteIndexFromThemeDefIndex(unsigned long themeDefIndex)
    {
        unsigned long index = 0;
        for (std::vector<CThemePaletteEntry>::iterator it = ThemePaletteEntryList.begin(); it != ThemePaletteEntryList.end(); ++it, ++index)
            if (index > 0 && it->ThemeDefIndex == themeDefIndex)
                return (unsigned char)index;
        return 0;
    }
#else
    unsigned char GetThemePaletteIndexFromThemeDefIndex(unsigned long themeDefIndex) const
    {
        unsigned long index = 0;
        for (std::vector<CThemePaletteEntry>::const_iterator it = ThemePaletteEntryList.begin(); it != ThemePaletteEntryList.end(); ++it, ++index)
            if (index > 0 && it->ThemeDefIndex == themeDefIndex)
                return (unsigned char)index;
        return 0;
    }
#endif
#ifdef FABLE_RETAIL_CMAP_FINDUNUSED_OUTOFLINE
    // Chunk Q28 (row 0x008F70F0): declared only; the TU defines the body out of class (retail 0x008F6F90 precedes the row in the same
    // object and VC7.1 expands it at the first call there only).
    unsigned char FindUnusedThemePaletteEntryIndex();                    // 0x008F6F90
#else
    unsigned char FindUnusedThemePaletteEntryIndex()                     // 0x008F6F90 ?FindUnusedThemePaletteEntryIndex@CMap@@IAEEXZ
    {
        unsigned long index = 0;
        for (std::vector<CThemePaletteEntry>::iterator it = ThemePaletteEntryList.begin(); it != ThemePaletteEntryList.end(); ++it, ++index)
            if (index > 0 && !it->ThemePaletteIndexUsed)
                return (unsigned char)index;
        return 0;
    }
#endif
    void ZeroAllUnusedThemePaletteEntries();                             // 0x008F6FC0
#ifdef FABLE_RETAIL_CMAP_ENGINEACCESSORS
    // wf3 (row 0x0081F240 CMap::CopyPos): the per-cell engine theme / blend accessors of the map's height map.
    // FableWin.pdb ?GetEngineThemeAtIncludingExtraCells@CMap@@IBEKJJK@Z, ?GetEngineBlendAtIncludingExtraCells@CMap@@IBEEJJK@Z,
    // ?SetEngineBlendAtIncludingExtraCells@CMap@@IAEXJJEK@Z (inline in retail: Ego_r 0x00679D40 / 0x00679E10 / 0x00679C60 have no
    // retail copy), ?SetEngineThemeAtIncludingExtraCells@CMap@@IAEXJJKK@Z (retail 0x0081EF30, out of line) and
    // ?CopyPos@CMap@@IAEXABV1@ABVC2DCoordI@@1@Z (retail 0x0081F240). Needs FABLE_RETAIL_CHEIGHTMAP_GETCELL and
    // FABLE_RETAIL_CHEIGHTMAPCELL_ACCESSORS (engine/CHeightMap.h is included above the class). No layout change.
protected:
    void SetEngineThemeAtIncludingExtraCells(long x, long y, unsigned long themeDefIndex, unsigned long layer);   // 0x0081EF30
    unsigned long GetEngineThemeAtIncludingExtraCells(long x, long y, unsigned long layer) const
    {
        return ThemePaletteEntryList[HeightMap->GetCell(C2DCoordI(x, y)).GetEngineThemePaletteIndex(layer)].ThemeDefIndex;
    }
    unsigned char GetEngineBlendAtIncludingExtraCells(long x, long y, unsigned long index) const
    {
        return HeightMap->GetCell(C2DCoordI(x, y)).GetEngineBlend(index);
    }
    void SetEngineBlendAtIncludingExtraCells(long x, long y, unsigned char blend, unsigned long index)
    {
        HeightMap->GetCell(C2DCoordI(x, y)).SetEngineBlend(blend, index);
    }
    void CopyPos(const CMap& source, const C2DCoordI& from, const C2DCoordI& to);   // 0x0081F240
#endif
protected: // NF75 (q10924): Ego_r.pdb / FableWin.pdb ?AddThemeDefIndexToPalette@CMap@@IAEEK@Z is protected (was public: here)
    unsigned char AddThemeDefIndexToPalette(unsigned long themeDefIndex); // 0x008F70F0
#endif
public:
#ifdef FABLE_RETAIL_CMAP_WORLDACCESSORS
    // Nested opt-in (chunk 1011, row 0x005FBAA0 CTCInventoryMap::GetRelativePosOnMiniMap): FableWin.pdb ?GetWorldSizeX@CMap@@QBEJXZ
    // (0x01C961E0), ?GetWorldSizeY@CMap@@QBEJXZ (0x01C96200) and ?GetWorldPosition@CMap@@QBEABVC2DCoordI@@XZ (0x0203A0F0), inline in
    // retail (0x005FBB04 / 0x005FBB28 / 0x005FBAD3 read WorldSizeX +0x1D0C, WorldSizeY +0x1D10, WorldPos +0x1D24 in place). No layout change.
    long GetWorldSizeX() const { return WorldSizeX; }
    long GetWorldSizeY() const { return WorldSizeY; }
    const C2DCoordI& GetWorldPosition() const { return WorldPos; }
#endif
#ifdef FABLE_RETAIL_MINIMAP_GRID_FIXTURE_PASS31
    // Ego_r 0067DA90 and FableWin public: map construction from an existing file.
    CMap(const CGameDefinitionManager&, CWorld&, unsigned long*, long, const C2DBoxI&, CAFile&, CASuspendableProcess*);
#endif
    void LoadBrushesFromFile(CAFile&);
#ifdef FABLE_RETAIL_CMAP_LOADFROMFILE
    // Nested opt-in (chunk 2055 scout, row 0x00821A80): Ego_r.pdb + FableWin.pdb ?LoadFromFile@CMap@@QAEXAAVCAFile@@PAVCASuspendableProcess@@@Z
    // (public, `ret 8`; the landed ctor 0x008224E0 binds this symbol to 0x00821A80, rebuild/oracles/reloc_bindings.tsv) and FableWin.pdb
    // ?HeightMapUnitToGameMapUnit@CMap@@SIJJ@Z (public static fastcall, inline in retail: `cdq ; and edx,3 ; add ; sar 2` at 0x0082208D /
    // 0x00822095; FableWin debug 12i/23b = plain /Od of this text, fwsize SAME). Needs FABLE_RETAIL_CMAP_THEMEPALETTE for the typed members.
    // Declarations / inline bodies only, no layout change.
    void LoadFromFile(CAFile& file, CASuspendableProcess* psuspendable_process);   // 0x00821A80
    static long FABLE_FASTCALL HeightMapUnitToGameMapUnit(long height_map_unit) { return height_map_unit / 4; }
#endif
    CScriptedMapBrush& CreateScriptedMapBrush(const CScriptedMapBrushInit&);
#ifdef FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
    // Opt-in (rows 0x0081E960, 0x008203A0, 0x00820AB0, 0x00820B80): the scripted map brush functions, names and access of the PDBs. Declarations only, no layout change.
    const CScriptedMapBrush& PeekScriptedMapBrush(long no) const;
    const CScriptedMapBrush& PeekScriptedMapBrush(const CCharString& name) const;
    CScriptedMapBrush& GetScriptedMapBrush(long no);
    CScriptedMapBrush& GetScriptedMapBrush(const CCharString& name);     // 0x0081E960
    void ApplyAllScriptedMapBrushes();                                   // 0x00820C90
    void ApplyScriptedMapBrush(const CCharString& name, bool use_script_time); // 0x00820B80
protected:
    void UpdateScriptedMapBrushes();                                     // 0x00820AB0
    void ApplyScriptedMapBrushUpdate(float interpolate, const CScriptedMapBrush& brush);   // 0x008203A0
public:
#endif
    bool IsPassableAt(const C2DCoordI&)const;
    bool IsPrefNavAt(const C2DCoordI&)const;
#ifdef FABLE_RETAIL_CMAP_HEIGHTAREACHANGED
    // Nested opt-in (chunk 1013, row 0x004FEB70 CWorldMap::HeightAreaChanged): Ego_r.pdb / FableWin.pdb ?HeightAreaChanged@CMap@@QAEXPBVC2DBoxI@@@Z
    // (Ego_r 0x006795D0), out of line in retail at 0x0081E810. Declaration only.
    void HeightAreaChanged(const C2DBoxI* area);                         // 0x0081E810
#ifdef FABLE_RETAIL_CMAP_WORLDUNITTOHEIGHTMAPUNIT
    // Opt-in (row 0x0081E810): FableWin.pdb, expanded in Fable.exe.
    static long FABLE_FASTCALL WorldUnitToHeightMapUnit(float world_unit) { return (long)world_unit; }
#endif
#endif
#ifdef FABLE_RETAIL_CMAP_NAVIGATIONLAYER
    // Chunk 847 (row 0x0063E590 CWorldMap::GetNavigationLayerAt): Ego_r.pdb ?GetNavigationLayerAt@CMap@@QBEJABVC3DVector@@@Z, out of
    // line in retail at 0x0081E920 (catalog CMap::GetNavigationLayerAt). Declaration only: no layout change.
    long GetNavigationLayerAt(const C3DVector&)const;
#endif
#ifdef FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND
    // Opt-in (NF62, row 0x0063A540 CWorldMap::GetThemeMinCameraSizeZOffsetAt): CWorldMap's theme TU calls the protected const
    // FABLE_RETAIL_CMAP_THEMESIZEZ members (0x0081FA90 from 0x0063A540), so CWorldMap is a friend of CMap, as CRegion's
    // FABLE_RETAIL_CREGION_LOADFROMFILE makes it (GOTCHAS NF29). Access only: no layout change.
    friend class CWorldMap;
#endif
#ifdef FABLE_RETAIL_CMAP_INITPASSABILITYFROMTHEMES
    // NF70 opt-in (round 7, row 0x008201E0): Ego_r.pdb 0x0067B410 / FableWin.pdb 0x02238570
    // ?InitPassabilityFromThemesIfNecessary@CMap@@QAEXABVC2DBoxI@@@Z and its callee Ego_r.pdb 0x0067A2A0 / FableWin.pdb 0x02239240
    // ?GetGroundFaceNormalAt@CMap@@QBE?AVC3DVector@@ABV2@@Z (retail 0x0081F6C0, out of line; landed 0x0063AB10 binds it). Declarations only
    // (C3DVector is forward-declared above under FABLE_RETAIL_CMAP_THEMESIZEZ); no layout change.
    void InitPassabilityFromThemesIfNecessary(const C2DBoxI& area);    // 0x008201E0
    C3DVector GetGroundFaceNormalAt(const C3DVector& pos) const;       // 0x0081F6C0
#endif
#ifdef FABLE_RETAIL_CMAP_THEMESIZEZ
    // NF63 (round 7, rows 0x0081FA20 / 0x0081FA90 / 0x008200B0 / 0x00820100 / 0x00820140): the theme size-Z family, protected const in
    // both PDBs (Ego_r.pdb 0x0067A530 / 0x006796E0 / 0x0067AC50 / 0x0067ACC0 / 0x0067B2D0 / 0x0067B320 / 0x0067B370, FableWin.pdb
    // ?GetStrongestEngineThemeAt@CMap@@IBEJABVC2DCoordI@@AAJ@Z 0x02230780 ... ?GetThemeMinCameraSizeZAt@CMap@@IBEMABVC3DVector@@@Z
    // 0x02232270); Ego_r order = retail order 0x0081F910 / 0x0081FA20 / 0x0081FA90 / 0x008200B0 / 0x00820100 / 0x00820140, and the
    // landed CWorldMap callers 0x0063A390 / 0x0063A540 / 0x0063A7E0 reach the same addresses. Declarations only; no layout change.
protected:
    long GetStrongestEngineThemeAt(const C2DCoordI& pos, long& strength) const;   // 0x0081F910
    float GetGroundSizeZAt(const C3DVector& pos) const;                            // 0x0081EA50
    float GetThemeSizeZOffsetAt(const C2DCoordI& pos) const;                       // 0x0081FA20
    float GetThemeMinCameraSizeZOffsetAt(const C2DCoordI& pos) const;              // 0x0081FA90
    float GetThemeSizeZAt(const C3DVector& pos) const;                             // 0x008200B0
    float GetThemeSizeZAt(const C2DCoordI& pos) const;                             // 0x00820100
    float GetThemeMinCameraSizeZAt(const C3DVector& pos) const;                    // 0x00820140
public:
#endif
#ifdef FABLE_RETAIL_CMAP_SETGROUNDSIZEZAT
    // Opt-in (kit NE3_POOL_1, rows 0x008201D0 and its caller CWorldMap::SetGroundSizeZAtBlock 0x0063A910): Ego_r.pdb / FableWin.pdb
    // ?SetGroundSizeZAt@CMap@@IAEXABVC2DCoordI@@M@Z (protected). Declaration only.
protected:
    void SetGroundSizeZAt(const C2DCoordI& pos, float size);                       // 0x008201D0
public:
#endif
#ifdef FABLE_RETAIL_CMAP_ENGINETHEMEAT
    // NF81 opt-in (round 7): Ego_r.pdb 0x00679A70 / 0x00679BD0 / 0x00679CA0 / 0x00679D80 and FableWin.pdb 0x02237B90 / 0x02237F90 /
    // 0x022380B0 / 0x02238200 ?SetEngineThemeAt@CMap@@IAEXJJKKW4EThemePaintType@@@Z, ?SetEngineBlendAt@CMap@@IAEXJJEKW4EThemePaintType@@@Z,
    // ?GetEngineThemeAt@CMap@@IBEKJJKW4EThemePaintType@@@Z, ?GetEngineBlendAt@CMap@@IBEEJJKW4EThemePaintType@@@Z (protected; Ego_r order =
    // retail 0x0081EE60 / 0x0081EFC0 / 0x0081F090 / 0x0081F170, out of line; the CWorldMap block accessors 0x0063A970..0x0063AAB0 call
    // them). Parameter names from Ego_d.pdb. Declarations only; no layout change.
protected:
    void SetEngineThemeAt(long x, long y, unsigned long theme_def_index, unsigned long index, EThemePaintType PaintType);   // 0x0081EE60
    void SetEngineBlendAt(long x, long y, unsigned char blend, unsigned long index, EThemePaintType PaintType);            // 0x0081EFC0
    unsigned long GetEngineThemeAt(long x, long y, unsigned long index, EThemePaintType PaintType) const;                  // 0x0081F090
    unsigned char GetEngineBlendAt(long x, long y, unsigned long index, EThemePaintType PaintType) const;                  // 0x0081F170
public:
#endif
#ifdef FABLE_RETAIL_CMAP_ALLOCATEMAPTHINGUID
    // Add-only opt-in (P4A round 24, row 0x004FB330 CWorldMap::AllocateMapThingUID): Ego_r.pdb (0x00679540) / FableWin.pdb (0x022391E0)
    // ?AllocateMapThingUID@CMap@@QAE_KXZ (public), out of line in retail at 0x0081E780 (the unsigned __int64 comes back in edx:eax).
    // Declaration only: no layout change.
public:
    unsigned __int64 AllocateMapThingUID();                              // 0x0081E780
#endif
};
FABLE_STATIC_ASSERT_AT(171, sizeof(CMap)==0x1d40);
#if defined(FABLE_RETAIL_CMAP_THEMESIZEZ) && defined(FABLE_RETAIL_CMAP_GETSTRONGESTENGINETHEMEAT_BODY)
// NF70 opt-in (round 7, q10724 / q10735): the one definition of Ego_r.pdb 0x0067A530 / FableWin.pdb 0x02230780
// ?GetStrongestEngineThemeAt@CMap@@IBEJABVC2DCoordI@@AAJ@Z (retail 0x0081F910: the strongest of a cell's three engine theme blends; the third
// weighs 3 - blend0 - blend1). Retail compiled it in one object with its callers GetThemeSizeZOffsetAt 0x0081FA20 / GetThemeMinCameraSizeZOffsetAt
// 0x0081FA90: they call it out of line, but VC7.1 sees that it only writes through `strength` and homes their strength local in the dead
// argument slot. Those rows define this macro and get the body `inline __declspec(noinline)` (a COMDAT, never expanded); the row 0x0081F910
// defines FABLE_RETAIL_CMAP_GETSTRONGESTENGINETHEMEAT_DEFINE too and so emits it as an ordinary out-of-line definition. Needs
// FABLE_RETAIL_CHEIGHTMAP_GETCELL, FABLE_RETAIL_CHEIGHTMAPCELL_ACCESSORS and FABLE_RETAIL_CMAP_ENGINEACCESSORS. No layout change.
#ifndef FABLE_RETAIL_CMAP_GETSTRONGESTENGINETHEMEAT_DEFINE
inline __declspec(noinline)
#endif
long CMap::GetStrongestEngineThemeAt(const C2DCoordI& pos, long& strength) const
{
    long best = 0;
    long bestIndex = -1;
    long blend0 = HeightMap->GetCell(pos).GetEngineBlend(0);
    if (blend0 > 0) {
        bestIndex = 0;
        best = blend0;
    }
    long remaining = 3 - blend0;
    long blend1 = HeightMap->GetCell(pos).GetEngineBlend(1);
    if (blend1 > best) {
        bestIndex = 1;
        best = blend1;
    }
    remaining -= blend1;
    if (remaining > best) {
        strength = remaining;
        return GetEngineThemeAtIncludingExtraCells(pos.X, pos.Y, 2);
    }
    strength = best;
    return GetEngineThemeAtIncludingExtraCells(pos.X, pos.Y, bestIndex);
}
#endif
#endif
