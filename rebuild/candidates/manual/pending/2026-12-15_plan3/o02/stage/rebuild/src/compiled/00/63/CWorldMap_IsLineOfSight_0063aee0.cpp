// CWorldMap::IsLineOfSight(const C3DVector& from, const C3DVector& to) const -- march from `from` to `to` one map block per step along the major axis; the line is blocked when the theme surface rises above it at all four corners of a block
// Leaf: ?IsLineOfSight@CWorldMap@@QBE_NABVC3DVector@@0@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0063AEE0, 514 bytes, `ret 8`, ebp frame (`and esp,-8`).
// Callees: _ftol 0x00BFEA70, and GetThemeSizeZAtBlock(const C2DCoordI&) 0x0063A7E0 inlined (kit o02: was spelt GetThemeMinCameraSizeZOffsetAt, 0x0063A5F0's name; IsPosInMap
//   0x004FC5B0, slot 17 GetMapNumberAt +0x44, slot 10 IsMapLoaded +0x28, ConvertWorldMapCoordsToLocalCoords 0x004FC3C0,
//   slot 19 PeekMap +0x4C, CMap::GetThemeSizeZAt 0x00820100); the block-corner offset table 0x01385818 {(0,1),(1,1),(1,0),(0,0)}.
// Layout: the landed 0x0063A7E0 CWorldMap model (retail offsets).
#include "fable_compiler.h"
#include <math.h>
#include "engine/C3DVector.h"


class C2DBoxI
{ public:
    long TLX;
    long TLY;
    long BRX;
    long BRY;
    bool Overlapping(const C2DBoxI& other) const;                 // 0x004FAB40
};

class CMap
{
public:
    bool IsPassableAt(const C2DCoordI& pos) const;                // 0x0081F3D0
    bool IsCameraPassableAt(const C2DCoordI& pos) const;          // 0x0081F460
    // theme/height TU callees (0x0063Axxx rows)
    float GetGroundSizeZAt(const C3DVector& localPos) const;      // 0x0081EA50
    float GetInterpolatedSizeZAt(const C3DVector& localPos) const; // 0x008200B0
    // Naming plan 3 kit o02 (n06 access leftovers; owner 2026-12-15 "Allow, with proof"): both are protected const in Ego_r, FableWin
    //   and Ego_d (?GetThemeMinCameraSizeZOffsetAt@CMap@@IBEMABVC2DCoordI@@@Z, ?GetThemeSizeZAt@CMap@@IBEMABVC2DCoordI@@@Z), and retail
    //   CWorldMap members call them on PeekMap(map) (0x0063A5F0 / 0x0063BB40 -> 0x0081FA90, 0x0063A7E0 -> 0x00820100), so CMap names
    //   CWorldMap a friend, as engine/CMap.h does (FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND). PDBs carry no friend records. Access only.
    friend class CWorldMap;
protected:
    float GetThemeMinCameraSizeZOffsetAt(const C2DCoordI& pos) const; // 0x0081FA90
    float GetThemeSizeZAt(const C2DCoordI& pos) const;            // 0x00820100
public:
    float GetGroundSizeZAt(const C2DCoordI& pos) const;           // 0x00820080
    long GetSoundAt(const C2DCoordI& pos) const;                  // 0x0081F590
    bool IsPassableAtBlock(const C2DCoordI& pos) const;           // 0x0081F630
    C3DVector GetGroundFaceNormalAt(const C3DVector& localPos) const; // 0x0081F6C0
    long GetStrongestEngineThemeAt(const C2DCoordI& pos, long* strength) const; // 0x0081F910
};

// CMapInfo (PDB: 72 bytes): Area C2DBoxI +0x00, PMap +0x10, LevelName +0x18, LevelScriptName +0x1C,
// MapUID +0x20, Used +0x24, Placed +0x25, Activated +0x26, Loading +0x27, ... IsSea +0x40.
class CMapInfo
{ public:
    C2DBoxI        Area;                 // +0x00
    void*          PMap_Data;            // +0x10
    void*          PMap_Info;            // +0x14
    void*          LevelName;            // +0x18
    void*          LevelScriptName;      // +0x1C
    unsigned long  MapUID;               // +0x20
    bool           Used;                 // +0x24
    bool           Placed;               // +0x25
    bool           Activated;            // +0x26
    bool           Loading;              // +0x27
    bool           LoadedOnPlayerProximity; // +0x28
    unsigned char  _pad29[3];
    void*          SerialiseScript;      // +0x2C
    unsigned long  LevStamp[2];          // +0x30
    unsigned long  TngStamp[2];          // +0x38
    bool           IsSea;                // +0x40
    unsigned char  _pad41[7];
};

// STLport vector<CMapInfo> (CArray<CMapInfo>), 12 bytes in retail.
struct CMapInfoArray
{
    CMapInfo* _M_start;
    CMapInfo* _M_finish;
    CMapInfo* _M_end_of_storage;
    CMapInfo* begin() const { return _M_start; }
    unsigned int size() const { return _M_finish - _M_start; }
    const CMapInfo& operator[](unsigned int n) const { return *(begin() + n); }
    CMapInfo& operator[](unsigned int n) { return *(_M_start + n); }
};

class CWorldMap
{
public:
    virtual ~CWorldMap();                                            // slot 0
    virtual void DeleteAllLevels();                                  // slot 1
    virtual void DeleteAllRegions();                                 // slot 2
    virtual void LoadFromFile();                                     // slot 3
    virtual void SaveToFile();                                       // slot 4
    virtual void RemoveLevel(long map);                              // slot 5
    virtual void LoadTopologyFromFile();                             // slot 6
    virtual void PostLoadTopology(long map);                         // slot 7
    virtual void ForceLoad(long map);                                // slot 8
    virtual void ForceUnload(long map);                              // slot 9
    virtual bool IsMapLoaded(long map) const;                        // slot 10 (+0x28) 0x004FC050
    virtual bool IsMapUsed(long map) const;                          // slot 11
    virtual long GetGranularity() const;                             // slot 12
    virtual const C2DBoxI& GetDimensions() const;                    // slot 13
    virtual CMap& GetMapAt(const C2DCoordI& pos);                    // slot 14
    virtual const CMap& PeekMapAt(const C2DCoordI& pos) const;       // slot 15
    // overloaded virtuals are laid out in reverse declaration order (C3DVector form is slot 16)
    virtual long GetMapNumberAt(const C2DCoordI& pos) const;         // slot 17 (+0x44) 0x004FC080
    virtual long GetMapNumberAt(const C3DVector& pos) const;         // slot 16 (+0x40) 0x004FC0C0
    virtual CMap& GetMap(long map);                                  // slot 18 (+0x48) 0x0051CE20
    virtual const CMap& PeekMap(long map) const;                     // slot 19 (+0x4C) 0x0051CE40

    long            f4;                    // +0x04
    void*           World;                 // +0x08
    void*           Component;             // +0x0C
    void*           PThingMapManager;      // +0x10
    unsigned long   LoadedScriptedMapBrushes[3]; // +0x14 STLport map (12 bytes)
    CMapInfoArray   Maps;                  // +0x20 CArray<CMapInfo>
    unsigned long   Regions[3];            // +0x2C vector<CRegion>
    unsigned long   RegionTime[3];         // +0x38 vector<long>
    void*           PRegionGraph_Data;     // +0x44
    void*           PRegionGraph_Info;     // +0x48
    bool            SoundThemesDisabled;   // +0x4C
    long            Granularity;           // +0x50
    long            GranularityShift;      // +0x54
    long            MapPlacementPitch;     // +0x58
    C2DBoxI         Area;                  // +0x5C
    unsigned short* MapPlacement_start;    // +0x6C vector<unsigned short>
    unsigned short* MapPlacement_finish;   // +0x70
    unsigned short* MapPlacement_eos;      // +0x74

    // out of line in this TU (CWorldMap.cpp, 0x004FCxxx)
    bool IsPosInMap(const C2DCoordI& pos) const;                     // 0x004FC5B0
    bool IsPosInMap(const C3DVector& pos) const;                     // 0x004FC600
    C2DCoordI ConvertWorldMapCoordsToLocalCoords(long map, const C2DCoordI& pos) const; // 0x004FC3C0
    C3DVector ConvertWorldMapCoordsToLocalCoords(long map, const C3DVector& pos) const; // 0x004FC2A0
    FABLE_FORCEINLINE float GetThemeSizeZAtBlock(const C2DCoordI& pos) const;   // 0x0063A7E0 (inlined here; kit o02: was 0x0063A5F0's name GetThemeMinCameraSizeZOffsetAt)
    bool IsLineOfSight(const C3DVector& from, const C3DVector& to) const;
};

FABLE_FORCEINLINE float CWorldMap::GetThemeSizeZAtBlock(const C2DCoordI& pos) const
{
    if (IsPosInMap(pos))
    {
        long map = GetMapNumberAt(pos);
        if (map != 0 && IsMapLoaded(map))
        {
            C2DCoordI local = ConvertWorldMapCoordsToLocalCoords(map, pos);
            const CMap& theMap = PeekMap(map);
            return theMap.GetThemeSizeZAt(local);
        }
    }
    return 0.0f;
}

struct SBlockOffset { long x, y; };
static SBlockOffset s_BlockCornerOffsets[4] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 0, 0 } };   // 0x01385818

bool CWorldMap::IsLineOfSight(const C3DVector& from, const C3DVector& to) const
{
    bool visible = true;
    C3DVector pos = from;
    float dx = to.X - from.X;
    float dy = to.Y - from.Y;
    float dz = to.Z - from.Z;
    float steps;
    C3DVector step;
    C3DVector& st = step;
    if (fabsf(dx) > fabsf(dy)) {
        steps = fabsf(dx);
        step.X = 1.0f;
        float inv = 1.0f / steps;
        step.Y = dy * inv;
        st.Z = dz * inv;
        if (dx < 0.0f)
            step.X = -1.0f;
    } else {
        steps = fabsf(dy);
        float inv = 1.0f / steps;
        step.Y = 1.0f;
        step.X = dx * inv;
        st.Z = dz * inv;
        if (dy < 0.0f)
            step.Y = -1.0f;
    }
    while (steps >= 1.0f) {
        unsigned char blocked = 0;
        for (long i = 0; i < 4; ++i) {
            C2DCoordI cell((long)((float)s_BlockCornerOffsets[i].x + pos.X), (long)((float)s_BlockCornerOffsets[i].y + pos.Y));
            if (GetThemeSizeZAtBlock(cell) > pos.Z)
                ++blocked;
            if (blocked == 4) {
                visible = false;
                break;
            }
        }
        if (!visible)
            break;
        pos.X += step.X;
        pos.Y += step.Y;
        pos.Z = step.Z + pos.Z;
        steps -= 1.0f;
    }
    return visible;
}