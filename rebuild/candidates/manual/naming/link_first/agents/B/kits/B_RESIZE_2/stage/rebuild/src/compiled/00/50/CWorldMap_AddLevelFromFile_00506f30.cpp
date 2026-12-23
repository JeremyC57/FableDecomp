// CWorldMap::AddLevelFromFile(const C2DCoordI&, const CCharString&) -- take the first unused map slot (index 1 up, else grow the map array by one), mark it used with the level name, place the level's world box at the position, give it a map UID and register it with the engine; returns the map index
// Leaf: ?AddLevelFromFile@CWorldMap@@IAEJABVC2DCoordI@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00506F30, 314 bytes (320 with padding), `ret 8`.
//   PDB ?AddLevelFromFile@CWorldMap@@QAEJABVC2DCoordI@@ABVCCharString@@@Z.
// Callees: std::vector<CMapInfo>::resize(unsigned int) 0x0051BE20 (label "GetAnimsWithNameStartingWith" is wrong, GOTCHAS chunk 173/179),
//   CCharString::operator=(const CCharString&) 0x0099EFB0, CWorldMap::GetLevelDimensions(const CCharString&) 0x00506E30
//   (C2DBoxI by hidden pointer), AllocateMapUID 0x004FCE20, CTBaseSingleton<CEngineManager>::Get 0x00436FB0 (label
//   "CGameJoystickManager" is wrong), CEngineManager::AddMap 0x006403A0, LoadLoadableGlobalThingsForLevel 0x004FBF60.
// Layout: CWorldMap Maps +0x20 (12-byte retail CArray, 0x48-byte CMapInfo: Area +0, LevelName +0x18, MapUID +0x20,
//   Used +0x24, Placed +0x25).
// Shape: a null-initialised slot pointer set inside the search loop (VC drops the test on the loop-exhausted path),
//   size() re-evaluated each iteration (`imul 38E38E39h ; sar 4` = /0x48); the box is a struct assignment, then
//   translated so its top-left sits at the position.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL            // 0x0051BE20
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/C2DCoordI.h"
#include "engine/C2DBoxI.h"
#include "engine/CCountedPointer.h"
#include "engine/CMapInfo.h"
#include "stlport/fable_containers.h"
class CEngineManager { public:
    static CEngineManager& __fastcall Get();           // 0x00436FB0 CTBaseSingleton<CEngineManager>::Get
    void AddMap(long map);                             // 0x006403A0
};
class CWorldMap {
public:
    unsigned char  _pad00[0x20];
    std::vector<CMapInfo> Maps;                        // +0x20
protected: unsigned long AllocateMapUID(long map); public:   // 0x004FCE20 (Ego_r + FableWin IAEKJ, protected)
    protected:
    void LoadLoadableGlobalThingsForLevel(long map);
    public:
   // 0x004FBF60
    C2DBoxI GetLevelDimensions(const CCharString& levelName) const;   // 0x00506E30 (Ego_r.pdb / FableWin.pdb const overload; NF70 q10744)
    protected:
    long AddLevelFromFile(const C2DCoordI& position, const CCharString& levelName);
    public:
};
long CWorldMap::AddLevelFromFile(const C2DCoordI& position, const CCharString& levelName)
{
    CMapInfo* info = 0;
    unsigned long map;
    for (map = 1; map < Maps.size(); ++map) {
        if (!Maps[map].Used) {
            info = &Maps[map];
            break;
        }
    }
    if (!info) {
        Maps.resize(Maps.size() + 1);
        map = Maps.size() - 1;
        info = &Maps[map];
    }
    info->Used = true;
    info->LevelName = levelName;
    info->Placed = false;
    info->Area = GetLevelDimensions(levelName);
    info->Area.BRX += position.X - info->Area.TLX;
    info->Area.BRY += position.Y - info->Area.TLY;
    info->Area.TLX = position.X;
    info->Area.TLY = position.Y;
    info->MapUID = AllocateMapUID(map);
    CEngineManager::Get().AddMap(map);
    LoadLoadableGlobalThingsForLevel(map);
    return map;
}