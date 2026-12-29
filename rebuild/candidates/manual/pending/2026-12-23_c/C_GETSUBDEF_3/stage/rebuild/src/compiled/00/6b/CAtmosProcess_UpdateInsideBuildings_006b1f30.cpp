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
// Layout (local models where the shared header cannot serve this row):
//   CAtmosProcess: retail InsideBuilding +0x14, ReverbType +0x18, ReverbLevel +0x1c (Ego_r +0x10/+0x14/+0x18; retail keeps
//     one more dword ahead of them): engine/CAtmosProcess.h.
//   CRegion: PDef +0x24 (Ego_r +0x2c past two 16-byte vectors): engine/CRegion.h.
//   CRegionDef: ReverbEnvironmentType +0x7c, ReverbEnvironmentLevel +0x80 (Ego_r +0x88/+0x8c, CSoundMap 0xc smaller);
//     a local model: engine/CRegionDef.h has the type as four bytes.
//   CGameDefinitionManager: PGlobalDef +0xd0 (landed CTCFollowed rows); engine/CGlobalDef.h: SoundGainLowerValueWhenInsideOutside
//     +0x138 (Ego_r +0x148, retail 0x10 lower as the landed FollowerIndicatorIcon +0x12c read shows).
//   CWorld, CWorldMap, CAIGameCameraBase, CMainGameComponent: engine/CWorld.h, engine/CWorldMap.h, engine/CAIGameCameraBase.h, engine/CMainGameComponent.h.
// SetGainFader: the group masks are NSoundDefines::EGainBits of the three PDBs, GAIN_BITS_EFFECT_INSIDE 0x800, _OUTSIDE 0x1000, _LOWERVOLUME_INSIDE 0x2000,
//   _LOWERVOLUME_OUTSIDE 0x4000; written as numbers, because no shared header has the enum yet.
// Shape:
//   - the camera query is GetRenderCamera(1.0f).PeekWorldPos(): a whole 0x38-byte CCamera return temporary sits above the
//     search box (+0x54..+0x8b), which is retail's 0x7c frame (a C3DVector-returning call packs to 0x44).
//   - GetAllThingsInRoughArea<.., CThingFilter_None> is the visible shared template of engine/CThingSearchTools.h with the switch set of
//     its home 0x006B2720. It never reads the empty filter; VC7.1 then homes the filter at the `checked` byte (+0x13) as retail does.
//   - The region def is the counted handle that CRegion::GetPRegionDef gives by value (in line: `inc [ebp+4]` ... `dec [ebp+4] ; jne`);
//     FableWin.exe 0x02468960 calls it there.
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
#include "engine/CCamera.h"
class CRegionDef : public CDefPointeeBase { public:
    unsigned char          _pad1c[0x7c - 0x1c];
    EReverbEnvironmentType ReverbEnvironmentType;           // +0x7c
    float                  ReverbEnvironmentLevel;          // +0x80
};
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#include "engine/CRegion.h"
#define FABLE_RETAIL_CWORLDMAP
#include "engine/CWorldMap.h"
#define FABLE_RETAIL_CAIGAMECAMERABASE
#include "engine/CAIGameCameraBase.h"
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "engine/CMainGameComponent.h"

#include "engine/CGlobalDef.h"
#include "engine/CASoundManager.h"
#include "engine/CAtmosProcess.h"

void CAtmosProcess::UpdateInsideBuildings()
{
    CWorld& world = CMainGameComponent::Get()->GetWorld();
    EReverbEnvironmentType reverbType = ReverbType;
    float reverbLevel = ReverbLevel;
    CDefPointer<const CRegionDef> def = world.GetWorldMap().GetRegion(world.GetWorldMap().GetLoadedRegion()).GetPRegionDef();
    if (!def.IsNull()) {
        reverbType = def->ReverbEnvironmentType;
        reverbLevel = def->ReverbEnvironmentLevel;
    }
    long wasInside = InsideBuilding;
    bool checked = false;
    if (CWorld::GetFrame() % 4 == 0) {
        checked = true;
        C3DVector pos = world.GetGameCamera()->GetRenderCamera(1.0f).PeekWorldPos();
        std::vector<const CThingBuilding*> buildings;
        long x = (long)pos.X;
        long y = (long)pos.Y;
        C2DBoxI area;
        area.TLX = x - 3;
        area.TLY = y - 3;
        area.BRX = x + 3;
        area.BRY = y + 3;
        CThingFilter_None filter;
        world.GetThingSearchTools().GetAllThingsInRoughArea<const CThingBuilding>(area, filter, buildings);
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
}
