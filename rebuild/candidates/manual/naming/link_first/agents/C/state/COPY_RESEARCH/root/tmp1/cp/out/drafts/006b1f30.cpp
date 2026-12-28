// CAtmosProcess::UpdateInsideBuildings() -- take the reverb environment from the current region's def; every fourth frame test whether the camera is inside a building near it (whose reverb then wins) and record it; when the inside flag changes, cross-fade the four atmos sound groups and touch every SOUND_THEME def; when the reverb changed, store it and apply it
// Leaf: ?UpdateInsideBuildings@CAtmosProcess@@AAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B1F30, length 811 bytes, plain `ret` (thiscall, no arguments).
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CASoundManager model is gone and its slots carry the header names (SetGainFader slot 46).
// Name: Ego_r.pdb ?UpdateInsideBuildings@CAtmosProcess@@AAEXXZ (private); callee ApplyReverbSettings 0x006B1600 is the PDB's
//   private ?ApplyReverbSettings@CAtmosProcess@@AAEXXZ (its body indexes a 0x54-byte reverb preset table by ReverbType and
//   hands ReverbLevel to the sound manager; its two callers are CAtmosProcess::Update 0x006B19FE and this row after the
//   ReverbType/ReverbLevel stores). The binding LoadMainTheme_006b1600 is descriptive and wrong (NAME_FIXES.tsv).
// Callees: CMainGameComponent::GetWorld (inline, PWorld +0x24), CWorld slot 12 GetWorldMap (+0x30, landed 0x004AE8B0),
//   CWorldMap::GetLoadedRegion 0x004FB150, CWorldMap::GetRegion(long) 0x004FB490, CWorld::GetFrame 0x0049D870,
//   CAIGameCameraBase slot 1 GetRenderCamera(float) (+0x04, CCamera by value; the model of the landed CWorld::GetGameLODCentre
//   0x0049DBE0), __ftol2 0x00BFEA70, CThingSearchTools::GetAllThingsInRoughArea<const CThingBuilding,
//   vector<const CThingBuilding*>, CThingFilter_None> 0x006B2720 (landed), CThingBuilding::IsPointInside 0x0082D000,
//   CThingBuilding::GetReverbSettings 0x0082D8C0, free 0x00BFEA14 (vector storage), CGameDefinitionManager::Get 0x0044C6B0,
//   CASoundManager slot 46 SetGainFader (+0xB8, the landed CNewFrontendGameComponent::InitialiseSounds model; no PDB
//   symbol in Ego_r / FableWin; name from the Fable Anniversary 360 PDB, agentSND 2026-11-10) on g_pSoundManager 0x013B8394 (labels DB spelling), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   CDefinitionManager::GetNoInstantiatedDefsOfType 0x009AD3B0 (landed), CDefinitionManager::GetDef<CSoundThemeDef> 0x006B25E0.
// Layout (local models; the shared headers differ from retail):
//   CAtmosProcess: retail InsideBuilding +0x14, ReverbType +0x18, ReverbLevel +0x1c (Ego_r +0x10/+0x14/+0x18; retail keeps
//     one more dword ahead of them): engine/CAtmosProcess.h.
//   CRegion: PDef +0x24 (Ego_r +0x2c past two 16-byte vectors; engine/CRegion.h carries the Ego_r offsets).
//   CRegionDef: ReverbEnvironmentType +0x7c, ReverbEnvironmentLevel +0x80 (Ego_r +0x88/+0x8c, CSoundMap 0xc smaller).
//   CGameDefinitionManager: PGlobalDef +0xd0 (landed CTCFollowed rows); CGlobalDef SoundGainLowerValueWhenInsideOutside
//     +0x138 (Ego_r +0x148, retail 0x10 lower as the landed FollowerIndicatorIcon +0x12c read shows).
//   CWorld / CAIGameCameraBase: the engine headers flatten the vptr, so local models carry the retail virtual slots.
//   CWorldMap / CRegion: the engine headers are included under the layout-define
//     pattern; the local models carry only what this row touches (methods, PDef at its retail offset).
// Shape:
//   - the camera query is GetRenderCamera(1.0f).WorldPosition: a whole 0x38-byte CCamera return temporary sits above the
//     search box (+0x54..+0x8b), which is retail's 0x7c frame (a C3DVector-returning call packs to 0x44).
//   - GetAllThingsInRoughArea<.., CThingFilter_None> is the visible shared template of engine/CThingSearchTools.h with the switch set of
//     its home 0x006B2720. It never reads the empty filter; VC7.1 then homes the filter at the `checked` byte (+0x13) as retail does.
//   - The region def is held as a raw pointer with the counted-pointee AddRef/Release written out (`inc [ebp+4]` ...
//     `dec [ebp+4] ; jne`). A CDefPointer<const CRegionDef> copy, or its pointer constructor over PDef.Get(), leaves a dead
//     `add eax,24h` (the PDef address) after GetRegion: retail reads the member word directly.
//   - GetDef<CSoundThemeDef> is the visible by-class-index template of engine/CDefinitionManager.h with the switch set of its home
//     0x006B25E0, which keeps the SOUND_THEME loop's CCharString and CDefPointer in retail's slots.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS   // to _CTCBASE: the switch set of 0x006B2720
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
// Inline-budget: noinline (shared-header switch _STLP_VECTOR_OVERFLOW_OUTOFLINE) -- _M_insert_overflow in the copy of 0x006B2720, which calls it in Fable.exe.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGBUILDING_TYPEFLAGS
#define FABLE_RETAIL_CTHINGBUILDING_DEFINITION   // GetReverbSettings
#define FABLE_RETAIL_CTHINGBUILDINGDEF
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
#define FABLE_RETAIL_CASOUNDMANAGER_ATMOSMAP
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING         // to _REREAD: the switch set of 0x006B25E0
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include <stddef.h>
#include "fable_string.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CSOUNDTHEMEDEF_PASS22
#include "engine/CSoundThemeDef.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up, Forward; };
class CCamera { public:                                   // 0x38 bytes (Ego_r.pdb)
    C3DVector       WorldPosition;                 // +0x00
    CRightHandedSet RHSet;                         // +0x0c
    bool            HeightLocked;                  // +0x24
    bool            ViewVecZLocked;                // +0x25
    unsigned long   FOVFlags;                      // +0x28
    float           HorizontalFOV;                 // +0x2c
    float           VerticalFOV;                   // +0x30
    float           Zoom;                          // +0x34
};
class CRegionDef : public CDefPointeeBase { public:
    unsigned char          _pad1c[0x7c - 0x1c];
    EReverbEnvironmentType ReverbEnvironmentType;           // +0x7c
    float                  ReverbEnvironmentLevel;          // +0x80
};
// Shared layout: engine/CRegion.h (layout-define pattern); the local model below keeps only the members/methods this row touches.
#define CRegion CRegionLayout
#include "engine/CRegion.h"
#undef CRegion
class CRegion { public:
    unsigned char                 _pad00[0x24];
    CDefPointer<const CRegionDef> PDef;                     // +0x24
};
// Shared layout: engine/CWorldMap.h (layout-define pattern); the local model below keeps only the members/methods this row touches.
#define CWorldMap CWorldMapLayout
#include "engine/CWorldMap.h"
#undef CWorldMap
class CWorldMap { public:
    long GetLoadedRegion() const;                           // 0x004FB150
    CRegion& GetRegion(long region);                        // 0x004FB490
};
// Shared layout: engine/CAIGameCameraBase.h (layout-define pattern); the local model below keeps header flattens the vptr into `void* __vftable`.
#define CAIGameCameraBase CAIGameCameraBaseLayout
#include "engine/CAIGameCameraBase.h"
#undef CAIGameCameraBase
class CAIGameCameraBase { public:
    virtual ~CAIGameCameraBase();
    virtual CCamera GetRenderCamera(float interpolation) const = 0;   // slot 1 (+0x04)
};
class CAFile; class CThingManager; class CInterpolationInfo; class CDisplayEngine; class CEnginePrimitivePrepareInfo;
// Shared layout: engine/CWorld.h (layout-define pattern); the local model below keeps header flattens the vptr into `void* __vftable`.
#define CWorld CWorldLayout
#include "engine/CWorld.h"
#undef CWorld
class CWorld { public:
    virtual ~CWorld();                                                          // slot 0
protected:
    virtual void PostLoadInit();                                                // slot 1
public:
    virtual void LoadWorldFromFile(CAFile& file, long version);                 // slot 2
    virtual CThingManager& GetThingManager();                                   // slot 3
    virtual const CThingManager& PeekThingManager() const;                      // slot 4
    virtual CCamera GetCurrentRenderCamera() const;                             // slot 6 (overloads go in reverse order)
    virtual CCamera GetCurrentRenderCamera(const CInterpolationInfo& info) const;   // slot 5
    virtual void PostInit(CDisplayEngine& display);                             // slot 7
    virtual C3DVector GetGameLODCentre() const;                                 // slot 8
    virtual void Init();                                                        // slot 9
    virtual void Uninitialise();                                                // slot 10
    virtual void PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info);   // slot 11
    virtual CWorldMap& GetWorldMap();                                           // slot 12 (+0x30)
    static long __fastcall GetFrame();                                          // 0x0049D870
    unsigned char      _pad04[0x20 - 0x04];
    CThingSearchTools* PThingSearchTools;                                       // +0x20
    unsigned char      _pad24[0x34 - 0x24];
    CAIGameCameraBase* PCurrentGameCamera;                                      // +0x34
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad00[0x24];
    CWorld*       PWorld;                                   // +0x24 (scoped_ptr<CWorld>)
    CWorld& GetWorld() { return *PWorld; }
};

class CGlobalDef : public CDefPointeeBase { public:
    unsigned char _pad1c[0x138 - 0x1c];
    float         SoundGainLowerValueWhenInsideOutside;     // +0x138
};
#include "engine/CASoundManager.h"
#include "engine/CAtmosProcess.h"

void CAtmosProcess::UpdateInsideBuildings()
{
    CWorld& world = CMainGameComponent::Get()->GetWorld();
    EReverbEnvironmentType reverbType = ReverbType;
    float reverbLevel = ReverbLevel;
    const CRegionDef* def = static_cast<const CRegionDef*>(world.GetWorldMap().GetRegion(world.GetWorldMap().GetLoadedRegion()).PDef.Object);
    if (def) {
        ++def->IVRefCount;
        reverbType = def->ReverbEnvironmentType;
        reverbLevel = def->ReverbEnvironmentLevel;
    }
    long wasInside = InsideBuilding;
    bool checked = false;
    if (CWorld::GetFrame() % 4 == 0) {
        checked = true;
        C3DVector pos = world.PCurrentGameCamera->GetRenderCamera(1.0f).WorldPosition;
        std::vector<const CThingBuilding*> buildings;
        long x = (long)pos.X;
        long y = (long)pos.Y;
        C2DBoxI area;
        area.TLX = x - 3;
        area.TLY = y - 3;
        area.BRX = x + 3;
        area.BRY = y + 3;
        CThingFilter_None filter;
        world.PThingSearchTools->GetAllThingsInRoughArea<const CThingBuilding>(area, filter, buildings);
        long inside = 0;
        for (std::vector<const CThingBuilding*>::iterator it = buildings.begin(); it != buildings.end(); ++it) {
            const CThingBuilding* building = *it;
            if (building->IsPointInside(pos)) {
                building->GetReverbSettings(reverbType, reverbLevel);
                inside = 1;
                break;
            }
        }
        InsideBuilding = inside;
    }
    if (wasInside != InsideBuilding) {
        float gain = CGameDefinitionManager::Get().PGlobalDef->SoundGainLowerValueWhenInsideOutside;
        if (InsideBuilding != 0) {
            PSoundManager->SetGainFader(0x800, 1.0f, 1000.0f);
            PSoundManager->SetGainFader(0x1000, 0.0f, 1000.0f);
            PSoundManager->SetGainFader(0x2000, 1.0f, 1000.0f);
            PSoundManager->SetGainFader(0x4000, gain, 1000.0f);
        } else {
            PSoundManager->SetGainFader(0x1000, 1.0f, 1000.0f);
            PSoundManager->SetGainFader(0x800, 0.0f, 1000.0f);
            PSoundManager->SetGainFader(0x4000, 1.0f, 1000.0f);
            PSoundManager->SetGainFader(0x2000, gain, 1000.0f);
        }
        long count;
        {
            CCharString type("SOUND_THEME");
            count = CGameDefinitionManager::Get().GetNoInstantiatedDefsOfType(type);
        }
        for (long i = 1; i < count; ++i) {
            CDefPointer<const CSoundThemeDef> theme;
            CCharString type("SOUND_THEME");
            CGameDefinitionManager::Get().GetDef<CSoundThemeDef>(type, i, &theme);
        }
    }
    if (checked) {
        if (reverbType != ReverbType || reverbLevel != ReverbLevel) {
            ReverbType = reverbType;
            ReverbLevel = reverbLevel;
            ApplyReverbSettings();
        }
    }
    if (def) {
        if (--def->IVRefCount == 0)
            def->Delete();
    }
}