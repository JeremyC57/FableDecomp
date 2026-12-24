// CMap::CMap(const CGameDefinitionManager& defs, CWorld& world, unsigned long* worldSeed, const C2DCoordI& worldPos, const CMapInit& init) -- build a new (empty) map of the given world size: sizes derived from the world size, empty brush containers, fresh height map, game map and theme palette
// Leaf: ??0CMap
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820CC0, length 350 bytes (padded to 352), `ret 14h`.
// Ego_r.pdb: `??0CMap@@QAE@ABVCGameDefinitionManager@@AAVCWorld@@PAKABVC2DCoordI@@ABVCMapInit@@@Z`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0 (the base at +4), malloc @ 0x00BFEA0E (the brush list's
//          0x5c-byte sentinel node), __ftol2 @ 0x00BFEA70, list<CScriptedMapBrush>::clear() @ 0x00824580,
//          vector<CScriptedMapBrushUpdateArea>::erase(first, last) @ 0x00825CF0, CMap::InitHeightMap @ 0x0081ED90,
//          CMap::InitGameMap @ 0x0081EE00, CMap::InitThemePalette @ 0x008F71A0 (protected, FableWin/Ego_r.pdb ?InitThemePalette@CMap@@IAEXXZ), CHeightMap::Clear @ 0x008F6050 (inline CMap::Clear,
//          landed 0x0081E7E0).
// Vtables: CIDrawMap 0x01272494 (stored by its inline ctor), CMap 0x0127252C, CMap's CBaseClassNonCopyable part 0x01272524.
// Layout: PDB CMap (0x1d50) less the debug container words: CachedVolumes +8, ScriptedMapBrushes (sentinel pointer) +0xc,
//   ScriptedMapBrushUpdateAreas (12-byte vector) +0x10, DefinitionManager +0x1c, World +0x20, WorldSeed +0x24, RippleBuffer +0x28,
//   ThemePaletteEntryList +0x1a6c, GameMap +0x1a78, HeightMap +0x1a7c, NoChangedHeightAreas +0x1d00, NoChangedGameAreas +0x1d04,
//   SeaLevel +0x1d08, WorldSizeX/Y +0x1d0c/+0x1d10, HeightMapSizeX/Y +0x1d14/+0x1d18, GameMapSizeX/Y +0x1d1c/+0x1d20,
//   WorldPos +0x1d24, MapUID +0x1d2c, ThingUIDCount +0x1d30, InitialisePassabilityFromThemes +0x1d38 (same as the landed CMap rows).
// Shape: the two vectors need the STLport _Vector_base + _STLP_alloc_proxy model (the end-of-storage zero store is then
//   scheduled after `lea edi,[esi+10h]`); game-map size = world size / 4 (`* 0.25f`, truncated), height-map size = game-map size * 4; the two containers are
//   cleared again in the body through their out-of-line clear()/erase().
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
extern "C" void* __cdecl malloc(unsigned int size);     // 0x00BFEA0E

class CWorld;
class CGameDefinitionManager;
class CCachedVolumes;
class CGameMap;

class C2DCoordI { public:
    long X, Y;
};

class C2DBoxI { public:
    C2DCoordI Min, Max;
};

class CMapInit { public:
    long WorldSizeX;
    long WorldSizeY;
};

class CThemePaletteEntry { public:
    unsigned long ThemeDefIndex;
    bool          ThemePaletteIndexUsed;
};

class CHeightMap { public:
private:
    void Clear();                                       // 0x008F6050 (NF35: Ego_r + FableWin private, AAE)
    friend class CMap;
};

template <class T> struct scoped_ptr {
    T* ptr;
    scoped_ptr() : ptr(0) {}
    T* operator->() const { return ptr; }
};

struct CScriptedMapBrushList {                         // retail STLport list<CScriptedMapBrush>: the sentinel pointer
    struct node { node* next; node* prev; unsigned char value[0x54]; };
    node* head;
    CScriptedMapBrushList() : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
    void clear();                                       // 0x00824580
};

template <class T> struct CAllocator {              // STLport allocator<T>: empty
    CAllocator() {}
};
template <class T> struct CAllocProxy : CAllocator<T> {   // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* m_data;
    CAllocProxy(const CAllocator<T>& alloc, T* p) : CAllocator<T>(alloc), m_data(p) {}
};
template <class T> struct CVectorBase {             // STLport _Vector_base<T, allocator<T> >
    T*             _M_start;
    T*             _M_finish;
    CAllocProxy<T> _M_end_of_storage;
    CVectorBase(const CAllocator<T>& alloc) : _M_start(0), _M_finish(0), _M_end_of_storage(alloc, 0) {}
};
template <class T> struct CRetailVector : CVectorBase<T> {   // STLport vector<T> (12 bytes)
    CRetailVector() : CVectorBase<T>(CAllocator<T>()) {}
    T* begin() { return this->_M_start; }
    T* end() { return this->_M_finish; }
    T* erase(T* first, T* last);
    void clear() { erase(begin(), end()); }
};

struct CScriptedMapBrushUpdateArea {
    C2DBoxI Area;
};

template <> CScriptedMapBrushUpdateArea* CRetailVector<CScriptedMapBrushUpdateArea>::erase(
    CScriptedMapBrushUpdateArea* first, CScriptedMapBrushUpdateArea* last);   // 0x00825CF0

class C2DExtentsI;
class C3DVector;
class CIDrawMap {
public:
    virtual ~CIDrawMap() {}
    virtual long DrawGetHeightMapSizeX() const = 0;                                            // slot 1
    virtual long DrawGetHeightMapSizeY() const = 0;                                            // slot 2
    virtual C2DExtentsI DrawGetHeightMapExtents() const = 0;                                   // slot 3
    virtual float DrawGetSizeZAt(const C3DVector *, float) const = 0;                          // slot 4
    virtual float DrawBlockGetSizeZAt(unsigned long, unsigned long, float) const = 0;          // slot 5
    virtual long DrawGetEngineThemeAt(long, long, long) const;                                 // slot 6  0x0081E220
    virtual unsigned char DrawGetEngineBlendAt(long, long, long) const;                        // slot 7  0x0081E230
    virtual float DrawGetSeaLevel(float) const = 0;                                            // slot 8
    virtual bool DrawFindLastUnblockedPosition(const C3DVector *, const C3DVector *, C3DVector *) const; // slot 9  0x0081E240
};

class CBaseClassNonCopyable {
    protected: CBaseClassNonCopyable(); public:                            // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();
};

class CMap : public CIDrawMap, public CBaseClassNonCopyable {
public:
    CMap(const CGameDefinitionManager& defs, CWorld& world, unsigned long* worldSeed, const C2DCoordI& worldPos, const CMapInit& init);
    virtual ~CMap();
    virtual long DrawGetHeightMapSizeX() const;
    virtual long DrawGetHeightMapSizeY() const;

protected:
    void InitHeightMap();                               // 0x0081ED90
    void InitGameMap();                                 // 0x0081EE00
    void InitThemePalette();                            // 0x008F71A0
public:
    void Clear()
    {
        HeightMap->Clear();
        NoChangedHeightAreas = 0;
        NoChangedGameAreas = 0;
        SeaLevel = 0;
    }

    scoped_ptr<CCachedVolumes>                CachedVolumes;                  // +0x08
    CScriptedMapBrushList                     ScriptedMapBrushes;             // +0x0c
    CRetailVector<CScriptedMapBrushUpdateArea> ScriptedMapBrushUpdateAreas;   // +0x10
    const CGameDefinitionManager*             DefinitionManager;              // +0x1c
    CWorld*                                   World;                          // +0x20
    unsigned long*                            WorldSeed;                      // +0x24
    float                                     RippleBuffer[41][41];           // +0x28
    CRetailVector<CThemePaletteEntry>         ThemePaletteEntryList;          // +0x1a6c
    scoped_ptr<CGameMap>                      GameMap;                        // +0x1a78
    scoped_ptr<CHeightMap>                    HeightMap;                      // +0x1a7c
    C2DBoxI                                   ChangedHeightAreas[20];         // +0x1a80
    C2DBoxI                                   ChangedGameAreas[20];           // +0x1bc0
    long                                      NoChangedHeightAreas;           // +0x1d00
    long                                      NoChangedGameAreas;             // +0x1d04
    long                                      SeaLevel;                       // +0x1d08
    long                                      WorldSizeX;                     // +0x1d0c
    long                                      WorldSizeY;                     // +0x1d10
    long                                      HeightMapSizeX;                 // +0x1d14
    long                                      HeightMapSizeY;                 // +0x1d18
    long                                      GameMapSizeX;                   // +0x1d1c
    long                                      GameMapSizeY;                   // +0x1d20
    C2DCoordI                                 WorldPos;                       // +0x1d24
    unsigned long                             MapUID;                         // +0x1d2c
    unsigned __int64                          ThingUIDCount;                  // +0x1d30
    bool                                      InitialisePassabilityFromThemes; // +0x1d38
};

CMap::CMap(const CGameDefinitionManager& defs, CWorld& world, unsigned long* worldSeed, const C2DCoordI& worldPos, const CMapInit& init)
    : DefinitionManager(&defs),
      World(&world),
      WorldSeed(worldSeed)
{
    WorldSizeX = init.WorldSizeX;
    WorldSizeY = init.WorldSizeY;
    InitialisePassabilityFromThemes = false;
    GameMapSizeX = (long)(WorldSizeX * 0.25f);
    GameMapSizeY = (long)(WorldSizeY * 0.25f);
    HeightMapSizeX = GameMapSizeX * 4;
    HeightMapSizeY = GameMapSizeY * 4;
    ScriptedMapBrushes.clear();
    ScriptedMapBrushUpdateAreas.clear();
    WorldPos = worldPos;
    InitHeightMap();
    InitGameMap();
    InitThemePalette();
    Clear();
    MapUID = 0;
    ThingUIDCount = 1;
}