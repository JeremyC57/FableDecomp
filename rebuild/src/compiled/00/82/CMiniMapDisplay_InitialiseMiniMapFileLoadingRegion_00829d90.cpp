// CMiniMapDisplay::InitialiseMiniMapFileLoading_Region(const CWorldRegion* region, const CCharString& levelName, bool regenerate)
//   -- reset the region minimap, make sure both minimap directories exist, size it for the region on the world map, then
//   build "<region name>.tga" in the cache and data directories and the level's "Data\\Levels\\<level>.wld" time stamp:
//   a data-directory TGA (else a cache-directory TGA) is loaded unless `regenerate` is set and the .wld is newer, in which
//   case the minimap is generated into the cache path; with neither file it is generated only when `regenerate` is set;
//   a loaded minimap builds its texture, which is kept at +0x50, and frees its data
// Leaf: ?InitialiseMiniMapFileLoading_Region@CMiniMapDisplay@@QAEXPBUCWorldRegion@@ABVCCharString@@_N@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00829D90, 648 bytes (`ret 0Ch`).
// Callees: CRegionMinimap 0x0066DBB0 Initialise / 0x0066CC40 InitialiseRegionMinimapSize / 0x0066CA80 LoadRegionMinimapTGAFile /
//   0x0066DC50 CreateRegionMinimapTGAFile (manifest "CParticleSimulation::Clear"; NF95 q11377 respell) / 0x0066C610 is-loaded (manifest
//   "C3DMeshInfo::HasPhysicsMesh") / 0x0066CB00 InitialiseTexture / 0x0066CAF0 texture getter (manifest "CModeBlock::GetAnimFilter")
//   / 0x0066C7A0 ReleaseSurface (manifest "CRenderTarget::DetachTarget"); PathExists 0x00999230 and CreateDirectory 0x009994A0
//   (__fastcall, const CWideString&); the world's slot 13 GetWorldMap via the main game component 0x013B86A0 (+0x24);
//   CCharString copy 0x0099EC30, operator+(const CCharString&, const char*) 0x0099F600 (__fastcall, manifest "AppendCString"),
//   ToWideString 0x0099E480, ~CCharString 0x0099EAE0, operator+(CWideString, CWideString) 0x0099BE70 and (CWideString,
//   const wchar_t*) 0x0099BF30 (__fastcall), CWideString(const wchar_t*) 0x0099B6B0, ~CWideString 0x0099B510,
//   CDateAndTime(7 longs) 0x009E9A70, GetFileModifiedTime 0x009992A0 (__fastcall, CDateAndTime by hidden pointer),
//   CDateAndTime compare 0x009E9BE0 (manifest "operator<", but it returns this > other: `setg` on the first differing field).
// Data: the minimap directories 0x013BAF38 (data, tried first) / 0x013BAF3C (cache, generation target) (CWideString globals),
//   ".tga" 0x01272588, L"Data\\Levels\\" 0x0122F3B4, L".wld" 0x01238508.
// Shape: the TGA name goes through an inline helper taking the CCharString by value (the GetName copy and the appended
//   string die right after ToWideString, whose result pointer is pushed after the append); the two time locals are
//   declared cache-first and assigned from GetFileModifiedTime temporaries (rep movsd), the .wld time is initialised directly.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAF38 minimapFilePathArtist (global; initializer 0x0121F530), was g_MiniMapDataDirectory.
//   0x013BAF3C minimapFilePathProgmr (global; initializer 0x0121F550), was g_MiniMapCacheDirectory.
class CWideString { public:
    void* Data;
    CWideString(const unsigned short* text);            // 0x0099B6B0
    ~CWideString();                                     // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& a, const CWideString& b);      // 0x0099BE70
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b);   // 0x0099BF30

class CCharString { public:
    void* Data;
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
    CWideString ToWideString() const;                   // 0x0099E480
};
CCharString __fastcall operator+(const CCharString& a, const char* b);   // 0x0099F600


class CDateAndTime { public:
    long Fields[7];
    CDateAndTime(long year = 0, unsigned long month = 0, unsigned long day = 0, unsigned long hour = 0, unsigned long minute = 0, unsigned long second = 0,
                 unsigned long millisecond = 0);                 // 0x009E9A70
    bool operator>(const CDateAndTime& other) const;    // 0x009E9BE0
};
// NF75 (round 7, land1117fu q10941): GetFileModifiedTime is CAFile's static member (engine/CAFile.h MODIFIEDTIME; Ego_r / FableWin
//   ?GetFileModifiedTime@CAFile@@SI?AVCDateAndTime@@ABVCWideString@@@Z, as the landed 0x00A60FB0 / 0x004091C0 bind it); was a free function.
//   The row's pre-existing local CAFile declaration moves below CDateAndTime to declare it.
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x009994A0 ?CreateDirectoryW@CAFile@@SIXABVCWideString@@@Z (was ?CreateDirectory@@YIXABVCWideString@@@Z)
class CAFile { public:
    static bool __fastcall PathExists(const CWideString& path);                                           // 0x00999230
    static CDateAndTime __fastcall GetFileModifiedTime(const CWideString& path);                          // 0x009992A0
 public: static void __fastcall CreateDirectoryW(CWideString const&); };

extern CWideString minimapFilePathArtist;              // 0x013BAF38
extern CWideString minimapFilePathProgmr;             // 0x013BAF3C

class CWorldMap;
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual CWorldMap* GetWorldMap();                   // slot 13
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x24];
    CWorld* World;                                      // +0x24
};

static inline CWideString ToWide(CCharString text)
{
    return text.ToWideString();
}

struct CWorldRegion {
    unsigned char _pad[0x18];
    CCharString Name;                                   // +0x18
    CCharString GetName() const { return Name; }
};

class CTexture;
struct CRegionMinimap {
    void Initialise();                                                      // 0x0066DBB0
    void InitialiseRegionMinimapSize(const CWorldMap& map, const class CRegion& region);   // 0x0066CC40
    void LoadRegionMinimapTGAFile(const CWideString& path);                 // 0x0066CA80
    void CreateRegionMinimapTGAFile(const CWorldMap& worldMap, const CWideString& filename);   // 0x0066DC50 (Ego_r.pdb / FableWin.pdb)
    bool IsValid() const;                                                   // 0x0066C610
    void InitialiseTexture();                                               // 0x0066CB00
    CTexture* GetTexture() const;                                           // 0x0066CAF0
    void ReleaseSurface();                                                  // 0x0066C7A0 (Ego_r.pdb / FableWin.pdb)
};

class CMiniMapDisplay { public:
    unsigned char _pad[0x50];
    CTexture* RegionTexture;                            // +0x50
    CRegionMinimap RegionMinimap;                       // +0x54
    void InitialiseMiniMapFileLoading_Region(const CWorldRegion* region, const CCharString& levelName, bool regenerate);
};

void CMiniMapDisplay::InitialiseMiniMapFileLoading_Region(const CWorldRegion* region, const CCharString& levelName,
                                                          bool regenerate)
{
    RegionMinimap.Initialise();
    if (!CAFile::PathExists(minimapFilePathArtist))
        CAFile::CreateDirectoryW(minimapFilePathArtist);
    if (!CAFile::PathExists(minimapFilePathProgmr))
        CAFile::CreateDirectoryW(minimapFilePathProgmr);
    CWorldMap* worldMap = CMainGameComponent::Get()->World->GetWorldMap();
    RegionMinimap.InitialiseRegionMinimapSize(*worldMap, *reinterpret_cast<const CRegion*>(region));
    CWideString tgaName = ToWide(region->GetName() + ".tga");
    CWideString cachePath = minimapFilePathProgmr + tgaName;
    CWideString dataPath = minimapFilePathArtist + tgaName;
    CDateAndTime cacheTime;
    CDateAndTime dataTime;
    CWideString levelsDir(L"Data\\Levels\\");
    CDateAndTime wldTime = CAFile::GetFileModifiedTime(levelsDir + levelName.ToWideString() + L".wld");
    if (CAFile::PathExists(dataPath)) {
        dataTime = CAFile::GetFileModifiedTime(dataPath);
        if (regenerate && wldTime > dataTime)
            RegionMinimap.CreateRegionMinimapTGAFile(*worldMap, cachePath);
        else
            RegionMinimap.LoadRegionMinimapTGAFile(dataPath);
    } else if (CAFile::PathExists(cachePath)) {
        cacheTime = CAFile::GetFileModifiedTime(cachePath);
        if (regenerate && wldTime > cacheTime)
            RegionMinimap.CreateRegionMinimapTGAFile(*worldMap, cachePath);
        else
            RegionMinimap.LoadRegionMinimapTGAFile(cachePath);
    } else if (regenerate)
        RegionMinimap.CreateRegionMinimapTGAFile(*worldMap, cachePath);
    if (RegionMinimap.IsValid()) {
        RegionMinimap.InitialiseTexture();
        RegionTexture = RegionMinimap.GetTexture();
        RegionMinimap.ReleaseSurface();
    }
}
// Naming (NF494, 2026-11-29): callee 0x0066C610 ?IsLoaded@CRegionMinimap@@QBE_NXZ (no PDB set) -> ?IsValid@CRegionMinimap@@QBE_NXZ (unit of 0x0066C610).
// Naming (CX1 link-first, 2026-12-19): callee 0x0066C7A0 is ?ReleaseSurface@CRegionMinimap@@QAEXXZ (Ego_r.pdb 0x006A1800 + FableWin.pdb 0x02185FB0); the row's earlier made-up `Free`+`Data` member name is in no PDB.
