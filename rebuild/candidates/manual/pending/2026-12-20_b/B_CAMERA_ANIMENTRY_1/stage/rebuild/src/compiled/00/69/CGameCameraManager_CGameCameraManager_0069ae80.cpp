// Leaf: ??0CGameCameraManager@@QAE@ABVCWorld@@@Z
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26 // P5C_DM_2: the by-name GetDef<T> copy this TU emits = its home (FableWin 0x01D7D8F0 order: Get, then SetDynamicCast)
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // P5C_DM_2: the GetDef<T> copies this TU emits = their homes (the re-reading SetDynamicCast)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_MEMBERS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_INIT
#define FABLE_RETAIL_CGAMECAMERAMANAGER_BUILDINGMODE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING_DEFINITION
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBUILDINGDEF
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_REMOVECOMBATCAMERAMODE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAMANAGERDEF_MODES
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETUPMAINCAMERAMANAGERSETDEF
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CWORLDMAP
#include "fable_string.h"
#include "engine/CGameCameraManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CBaseInit.h"
#include "engine/NCameraModes_CStringAndCage.h"
#include "engine/CCameraManagerSetDef.h"
#include "engine/EPlayerMode.h"
#include "engine/CThing.h"
#include "engine/CThingBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
class CCameraModeDef;
class CCameraManagerSetDef;

namespace NCameraModes {
// The five registered modes with no shared header yet: only the nested factory and the two inline statics the constructor expands
// (FableWin.pdb ?StatAlloc@<Mode>@NCameraModes@@SIPAVCBaseInit@2@XZ / ?StatGetModeType@<Mode>@NCameraModes@@SI?AW4EMode@2@XZ;
// ?Alloc@<Mode>Init@<Mode>@NCameraModes@@UBE.. at the init vtables' slot 0). Members not modelled (header debt).
class CFirstPerson {
public:
    class CFirstPersonInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x008738F0
    };
    static CBaseInit* FABLE_FASTCALL StatAlloc() { return new CFirstPersonInit; }             // vptr 0x0125C274
    static EMode FABLE_FASTCALL StatGetModeType() { return static_cast<EMode>(4); }
};
class CLookAtFront {
public:
    class CLookAtFrontInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x00873930
    };
    static CBaseInit* FABLE_FASTCALL StatAlloc() { return new CLookAtFrontInit; }             // vptr 0x0125C27C
    static EMode FABLE_FASTCALL StatGetModeType() { return static_cast<EMode>(0xd); }
};
class CSACCombat {
public:
    class CSACCombatInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x008731B0
    };
    static CBaseInit* FABLE_FASTCALL StatAlloc() { return new CSACCombatInit; }               // vptr 0x0125C26C
    static EMode FABLE_FASTCALL StatGetModeType() { return static_cast<EMode>(0xe); }
};
class CPCMouseLook {
public:
    class CPCMouseLookInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x00874770
    };
    static CBaseInit* FABLE_FASTCALL StatAlloc() { return new CPCMouseLookInit; }             // vptr 0x0125C284
    static EMode FABLE_FASTCALL StatGetModeType() { return static_cast<EMode>(0x11); }
};
class CZTargetNew {
public:
    class CZTargetNewInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x00873200
    };
    static CBaseInit* FABLE_FASTCALL StatAlloc() { return new CZTargetNewInit; }              // vptr 0x0125C264
    static EMode FABLE_FASTCALL StatGetModeType() { return static_cast<EMode>(0xb); }
};
class CProjectileWeapon {
public:
    static void FABLE_FASTCALL StatRegisterMode();                       // 0x00878A50 ?StatRegisterMode@CProjectileWeapon@NCameraModes@@SIXXZ
};
}

namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8
extern bool g_CameraManagerDebugFlag;                                    // 0x013BA8D5 (descriptive; written only here)
extern bool g_PreloadScriptedCameras;                                    // 0x013BA8D4 (descriptive; SetScriptedCameraMode 0x00699F0F tests it)

// The out-of-line set-def installer that precedes the constructor in the retail TU (0x0069AC90, landed): its body is visible here, as
// in retail's TU, so VC7.1 knows the call only reads the constructor's camera-manager-set local (no capture: the local shares the
// dead parameter word and is released as `mov ecx,[esp+38h] ; dec [ecx+4] ; jne`, 0x0069B5A3).
#pragma auto_inline(off)
void CGameCameraManager::SetCameraManagerDef(const CDefPointer<const CCameraManagerDef>& def)
{
    PDef = def;
    InitManualCameraList();
    InitSpecialCameraList();
    PushCurrentManualMode();
}
#pragma auto_inline(on)
void CGameCameraManager::PushCombatCameraMode()
{
    CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().RemoveMode(PLAYER_MODE_VIEW_HERO);
    long index = PCameraManagerSet->CameraManagerPCCombat;
    CDefPointer<const CCameraManagerDef> def;
    World.PeekDefinitionManager().GetDef(index, &def);
    SetCameraManagerDef(def);
    ObservedThingInMelee = true;
}
void CGameCameraManager::RemoveCombatCameraMode()
{
    if (!CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().HasMode(PLAYER_MODE_VIEW_HERO)) {
        long index = PCameraManagerSet->CameraManagerPCMain;
        CDefPointer<const CCameraManagerDef> def;
        World.PeekDefinitionManager().GetDef(index, &def);
        SetCameraManagerDef(def);
        ObservedThingInMelee = false;
    }
}
#pragma auto_inline(off)
void CGameCameraManager::SetCameraManagerSetDef(const CDefPointer<const CCameraManagerSetDef>& def)
{
    PCameraManagerSet = def;
    long index = def->CameraManagerPCMain;
    CDefPointer<const CCameraManagerDef> manager_def;
    World.PeekDefinitionManager().GetDef(index, &manager_def);
    SetCameraManagerDef(manager_def);
}
#pragma auto_inline(on)
void CGameCameraManager::SetUpMainCameraManagerSetDef()
{
    const CWorld& world = World;
    CDefPointer<const CRegionDef> regionDef(world.PeekWorldMap().GetRegion(world.PeekWorldMap().GetLoadedRegion()).GetPRegionDef());
    if (regionDef.Get()) {
        CDefPointer<const CCameraManagerSetDef> setDef;
        if (regionDef->CameraManagerSetIndex > 0) {
            World.PeekDefinitionManager().GetDef(regionDef->CameraManagerSetIndex, &setDef);
        } else {
            CCharString name("CAMERA_MANAGER_SET_DEFAULT", -1);
            World.PeekDefinitionManager().GetDef(name, &setDef);
        }
        SetCameraManagerSetDef(setDef);
    }
}
#ifndef FABLE_CAMERA_MANAGER_UNIT_WITHOUT_CTOR   // set by the rows that include this unit for one member: only the constructor stores class tables, so they write none out
CGameCameraManager::CGameCameraManager(const CWorld& world)
    : Camera(C3DVector(0.0f, 0.0f, 0.0f), C3DVector(1.0f, 0.0f, 0.0f), C3DVector(0.0f, 0.0f, 1.0f), 0.19444f, 0.0f),
      OldCamera(Camera),
      World(world),
      CamTools(*this),
      ObservedThingInMelee(false),
      ObservedThingInBuilding(false),
      ChangeInControlDirection(true),
      InsideHeroCount(0),
      ControlAngleXY(0.0f),
      AngleChange(false),
      ControlNoControlMovement(true),
      ControlNoControlMovementStartFrame(0),
      RightStickLookAroundAngles(0.0f, 0.0f),
      RightStickTargetLookAroundAngles(0.0f, 0.0f),
      ScriptedCameraRemoveTimer(-1),
      CameraPreload(false),
      CameraPreloadUseFastMode(false),
      ScriptHasPreloadedCamera(false),
      UsingCameraManually(false),
      BlockModeChange(false),
      ScriptedCameraPreloadFlag(false),
      DrawDebugGraphics(0)
{
    CamRSLookAroundDeltaTheta = 0.03f;
    CamZoomMinHeightFactor = 1.0f / 3.0f;
    AutoFOVZoomInCombat = true;
    CamAutoGoBehind = false;
    LimitMinMaxWorldHeight = false;
    g_CameraManagerDebugFlag = false;
    g_PreloadScriptedCameras = false;

    RegisteredModes.insert(std::make_pair(NCameraModes::CStringAndCage::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CStringAndCage::StatAlloc())));
    RegisteredModes.insert(std::make_pair(NCameraModes::CFirstPerson::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CFirstPerson::StatAlloc())));
    RegisteredModes.insert(std::make_pair(NCameraModes::CLookAtFront::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CLookAtFront::StatAlloc())));
    RegisteredModes.insert(std::make_pair(NCameraModes::CSACCombat::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CSACCombat::StatAlloc())));
    RegisteredModes.insert(std::make_pair(NCameraModes::CPCMouseLook::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CPCMouseLook::StatAlloc())));
    RegisteredModes.insert(std::make_pair(NCameraModes::CZTargetNew::StatGetModeType(), CCountedPointer<NCameraModes::CBaseInit>(NCameraModes::CZTargetNew::StatAlloc())));

    NCameraModes::CProjectileWeapon::StatRegisterMode();

    const CGameDefinitionManager& definition_manager = world.PeekDefinitionManager();
    definition_manager.GetDef("CAMERA_MODE_MODE_NULL", &DEFAULT_CAMERA_MODE_DEF);
    CDefPointer<const CCameraManagerSetDef> camera_manager_set;
    definition_manager.GetDef("CAMERA_MANAGER_SET_DEFAULT", &camera_manager_set);
    CameraListIndex = InitialModeCameraListIndex = CameraList.end();
    SpecialCameraListIndex = SpecialCameraList.end();
    SetCameraManagerSetDef(camera_manager_set);
}
#endif
