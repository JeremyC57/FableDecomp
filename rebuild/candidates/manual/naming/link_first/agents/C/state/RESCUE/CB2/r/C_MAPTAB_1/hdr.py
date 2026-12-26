S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_MAPTAB_1/'; import sys
W=(sys.argv[1] if len(sys.argv)>1 else S+'wt_cb2_h')+'/rebuild/include/engine/'
t=open(W+'CScriptedMapBrush.h').read()
a='''public:
    virtual ~CScriptedMapBrush();
    void SetGameHeight'''
assert t.count(a)==1
t=t.replace(a,'''public:
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
    // Opt-in (class tables, 0x01272518): the two written constructors of both PDBs, public. The copy constructor 0x00827040 is
    // compiler-generated in both PDBs and so is not declared.
    CScriptedMapBrush();                                        // 0x0082E6E0
    CScriptedMapBrush(const CScriptedMapBrushInit& init);       // 0x0082E600
#endif
    virtual ~CScriptedMapBrush();
    void SetGameHeight''')
open(R+'inc/engine/CScriptedMapBrush.h','w').write(t)

# CIDrawMap.h: the written, empty destructor
t=open(W+'CIDrawMap.h').read()
a='    virtual ~CIDrawMap();\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CIDRAWMAP_INLINE_DTOR
    // Opt-in (class tables, 0x01272494): written in both PDBs and expanded in ~CMap (0x00820F6F) and in 0x0081E250, so empty and in the class.
    virtual ~CIDrawMap() { }
#else
'''+a+'#endif\n')
open(R+'inc/engine/CIDrawMap.h','w').write(t)

# CMap.h: the whole class
t=open(W+'CMap.h').read()
a='class CGameDefinitionManager;class CWorld;\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CMAP_CLASS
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
'''+a)
a='''protected:
#ifdef FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
    boost::scoped_ptr<CCachedVolumes> CachedVolumes;
'''; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CMAP_CLASS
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
        CScriptedMapBrushUpdateArea(float timer, const CCharString& name);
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
''')
open(R+'inc/engine/CMap.h','w').write(t)

# CWorldMap.h: DeregisterScriptedMapBrush
t=open(W+'CWorldMap.h').read()
a='#ifdef FABLE_RETAIL_CWORLDMAP_SETREGIONSASCONNECTED\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CWORLDMAP_DEREGISTERSCRIPTEDMAPBRUSH
    // Opt-in (row 0x00820E20): ?DeregisterScriptedMapBrush@CWorldMap@@QAEXABVCScriptedMapBrush@@@Z in Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
    void DeregisterScriptedMapBrush(const class CScriptedMapBrush& brush);         // 0x004FE5B0
#endif
'''+a)
open(R+'inc/engine/CWorldMap.h','w').write(t)
