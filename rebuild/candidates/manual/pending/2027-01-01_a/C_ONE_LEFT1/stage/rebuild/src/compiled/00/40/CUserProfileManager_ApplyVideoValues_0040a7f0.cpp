// 0040A7F0 CUserProfileManager::ApplyVideoValues -- statements and local names from FableWin.pdb / FableWin 0x01882F20
// Grade: RELOCATION_MATCH (1941 bytes) -- B12B run 10, v/w6.cpp
// Loop form: FableWin 0x01882F20 shows its for-scope `xor ecx,ecx ; je ; jmp` (`if(false){} else for`) before each of the three mode loops
//   (0x01883192, 0x01883596, 0x01883BD6); the same form here.
// Include-order: <math.h> added (a header the TU plausibly had) -- FableWin calls ?abs@@YIJJ@Z (0x01882460, `long abs(long)` -> labs) at 0x01883267 / 0x01883284, the C++ overload
//   <math.h> declares (VC7.1 math.h: inline long abs(long) { return labs(_X); }); with it retail's refresh pick and register / frame
//   assignment follow (w3: DIFFER 8 hunks without the ctor order; v3 with neither: 115 hunks).
// Header: CEngineVideoOptions ctor in FableWin member order (FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR_MEMBER_ORDER, hdr/README.md).
// Same-TU bodies (R3 debt as in the landed siblings 0x00409B70 / 0x0040C790): GetConfigOptionsDefaultsDef 0x004083E0 and
//   ConvertFloatToVideoOptionQuality 0x00406820 must stay visible (w5 declaration-only: DIFFER(2043v1941)); copies equal retail (pick-any).
// Leaf: ?ApplyVideoValues@CUserProfileManager@@IAEXXZ
// Flags: none
// Three copies of one block (FableWin.pdb: each with its own modes, pdefaults, min_size, refresh_rate, it, mode, anti_aliasing_modes):
// the new-profile values, the live values, and (inside the hero / in-game-menu scopes) the reset defaults when the engine rejects them.
// Same-TU bodies: GetConfigOptionsDefaultsDef 0x004083E0 and ConvertFloatToVideoOptionQuality 0x00406820 (as in the landed siblings).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASS22_DEFAULTS
#define FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_PASS22
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVE_PUBLIC
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_NEWPROFILE_VIDEO
#define FABLE_RETAIL_CUSERPROFILEMANAGER_APPLYVIDEOVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_CTOR_PASS26
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING
#define FABLE_RETAIL_CDISPLAYMANAGER_ENUMERATE_MODES_PASS26
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RENDERUIBACKGROUND
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER
#define FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR
#define FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR_MEMBER_ORDER
#define FABLE_RETAIL_C2DEXTENTSF_INITIALISE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_RESETDIMENSIONS_INLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#define FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#define FABLE_RETAIL_CARRAY
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "fable_user_profile.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CStartupDefinitionManager.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CNewFrontendGameComponent.h"
#include "engine/C2DExtentsI.h"
#include "engine/C2DExtentsF.h"
#include "engine/CArray.h"
#include "engine/CEngineVideoOptions.h"
#include "engine/CIEngine.h"
#include "engine/CDisplayEngine.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CConfigOptionsDefaultsDef.h"
#include <stdlib.h>
#include <math.h>

extern const long g_refreshRateOptions[4];                           // 0x0122DE30

// 0x004083E0 (landed; same-TU body as in the siblings 0x00409B70 / 0x0040C790).
CDefPointer<const CConfigOptionsDefaultsDef> CUserProfileManager::GetConfigOptionsDefaultsDef() const
{
    CDefPointer<const CConfigOptionsDefaultsDef> result;
    if (CMainGameComponent::Get())
    {
        long index;
        {
            CCharString name("CONFIG_OPTIONS_DEFAULTS_DEF", -1);
            index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
        }
        CGameDefinitionManager::Get().CDefinitionManager::GetDef(index, &result);
    }
    else if (CNewFrontendGameComponent::Get())
    {
        long index;
        {
            CCharString name("CONFIG_OPTIONS_DEFAULTS_DEF", -1);
            index = CStartupDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
        }
        CStartupDefinitionManager::Get().GetDef(index, &result);
    }
    return result;
}



// Ego_r.pdb 0x004054D0 / FableWin.pdb ?GetDisplayModes@CUserProfileManager@@QBE..; in place here (0x0040A8B2 and later) as in the sibling 0x00409B70; the function itself is row 0x00406880.
#include "engine/CUserProfileManager_GetDisplayModes.h"

EEngineVideoOptionQuality CUserProfileManager::ConvertFloatToVideoOptionQuality(float value)   // 0x00406820 (landed; same-TU body)
{
    EEngineVideoOptionQuality quality = ENGINE_VIDEO_OPTION_QUALITY_LOW;
    if (value >= 0.0f)
        quality = ENGINE_VIDEO_OPTION_QUALITY_LOW;
    if (value >= 1.0f)
        quality = ENGINE_VIDEO_OPTION_QUALITY_NORMAL;
    if (value >= 2.0f)
        quality = ENGINE_VIDEO_OPTION_QUALITY_HIGH;
    if (value >= 3.0f)
        quality = ENGINE_VIDEO_OPTION_QUALITY_HIGHEST;
    return quality;
}

void CUserProfileManager::ApplyVideoValues()
{
    CEngineVideoOptions options;
    if (UseNewProfileValues) {
        switch (ScreenAspectRatioNewProfile) {
        case 0: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
        case 1: options.ScreenAspectRatio.Initialise(4.0f, 3.0f); break;
        case 2: options.ScreenAspectRatio.Initialise(16.0f, 9.0f); break;
        default: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
        }
        options.MeshDetail = ConvertFloatToVideoOptionQuality(MeshDetailNewProfile);
        options.TextureDetail = ConvertFloatToVideoOptionQuality(TextureDetailNewProfile);
        options.ShadowQuality = ConvertFloatToVideoOptionQuality(ShadowDetailNewProfile);
        options.EffectsQuality = ConvertFloatToVideoOptionQuality(EffectsDetailNewProfile);
        options.BitsPerPixel = GetDisplayModes()[ResolutionNewProfile].BitsPerPixel;
        options.ScreenResolution = GetDisplayModes()[ResolutionNewProfile].Dimensions;
        CArray<CDisplayModeDesc> modes;
        CDefPointer<const CConfigOptionsDefaultsDef> pdefaults = GetConfigOptionsDefaultsDef();
        C2DExtentsI min_size(1024, 768);
        if (!pdefaults.IsNull())
            min_size.Initialise(pdefaults->MinResolutionWidth, pdefaults->MinResolutionHeight);
        GFGetSystemManager()->GetDisplayManager()->EnumerateDisplayModes(modes, min_size, C2DExtentsI(0x7fff, 0x7fff));
        long refresh_rate = GetDisplayModes()[ResolutionNewProfile].RefreshRate;
        if(false){} else for (CArray<CDisplayModeDesc>::iterator it = modes.begin(); it != modes.end(); ++it) {
            CDisplayModeDesc mode = *it;
            if (mode.Dimensions.X == options.ScreenResolution.X && mode.Dimensions.Y == options.ScreenResolution.Y && mode.BitsPerPixel == options.BitsPerPixel) {
                if (abs(g_refreshRateOptions[RefreshRateNewProfile] - mode.RefreshRate) < abs(g_refreshRateOptions[RefreshRateNewProfile] - refresh_rate))
                    refresh_rate = mode.RefreshRate;
            }
        }
        options.RefreshRate = refresh_rate;
        CArray<ESurfaceMultisampleType> anti_aliasing_modes;
        GFGetSystemManager()->GetDisplayManager()->EnumerateAntiAliasingModes(anti_aliasing_modes);
        options.Antialiasing = anti_aliasing_modes[AntialiasingNewProfile];
        options.VerticalSync = VerticalSyncEnabledNewProfile;
        if (CMainGameComponent::Get())
            CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().SetVideoOptions(options);
    } else {
        switch (ScreenAspectRatio) {
        case 0: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
        case 1: options.ScreenAspectRatio.Initialise(4.0f, 3.0f); break;
        case 2: options.ScreenAspectRatio.Initialise(16.0f, 9.0f); break;
        default: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
        }
        options.MeshDetail = ConvertFloatToVideoOptionQuality(MeshDetail);
        options.TextureDetail = ConvertFloatToVideoOptionQuality(TextureDetail);
        options.ShadowQuality = ConvertFloatToVideoOptionQuality(ShadowDetail);
        options.EffectsQuality = ConvertFloatToVideoOptionQuality(EffectsDetail);
        options.BitsPerPixel = GetDisplayModes()[Resolution].BitsPerPixel;
        options.ScreenResolution = GetDisplayModes()[Resolution].Dimensions;
        CArray<CDisplayModeDesc> modes;
        CDefPointer<const CConfigOptionsDefaultsDef> pdefaults = GetConfigOptionsDefaultsDef();
        C2DExtentsI min_size(1024, 768);
        if (!pdefaults.IsNull())
            min_size.Initialise(pdefaults->MinResolutionWidth, pdefaults->MinResolutionHeight);
        GFGetSystemManager()->GetDisplayManager()->EnumerateDisplayModes(modes, min_size, C2DExtentsI(0x7fff, 0x7fff));
        long refresh_rate = GetDisplayModes()[Resolution].RefreshRate;
        if(false){} else for (CArray<CDisplayModeDesc>::iterator it = modes.begin(); it != modes.end(); ++it) {
            CDisplayModeDesc mode = *it;
            if (mode.Dimensions.X == options.ScreenResolution.X && mode.Dimensions.Y == options.ScreenResolution.Y && mode.BitsPerPixel == options.BitsPerPixel) {
                if (abs(g_refreshRateOptions[RefreshRate] - mode.RefreshRate) < abs(g_refreshRateOptions[RefreshRate] - refresh_rate))
                    refresh_rate = mode.RefreshRate;
            }
        }
        options.RefreshRate = refresh_rate;
        CArray<ESurfaceMultisampleType> anti_aliasing_modes;
        GFGetSystemManager()->GetDisplayManager()->EnumerateAntiAliasingModes(anti_aliasing_modes);
        options.Antialiasing = anti_aliasing_modes[Antialiasing];
        options.VerticalSync = VerticalSyncEnabled;
        if (CMainGameComponent::Get()) {
            if (!CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().SetVideoOptions(options)) {
                NUISystem::CUIScreenUnitConverter::ResetDimensions();
                VideoChangesAccepted = false;
                CThing* pHero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPPlayerCharacterThing();
                if (IS_THING_ALIVE(pHero)) {
                    CTCInGameMenu* pInGameMenu = 0;
                    pHero->GetTC(&pInGameMenu);
                    if (pInGameMenu && pInGameMenu->IsOpen()) {
                        pInGameMenu->VideoOptionsNotAccepted();
                    } else {
                        ScreenAspectRatio = 0;
                        Resolution = 0;
                        RefreshRate = 0;
                        MeshDetail = 0.0f;
                        TextureDetail = 0.0f;
                        ShadowDetail = 0.0f;
                        EffectsDetail = 0.0f;
                        Antialiasing = 0;
                        VerticalSyncEnabled = true;
                        switch (ScreenAspectRatio) {
                        case 0: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
                        case 1: options.ScreenAspectRatio.Initialise(4.0f, 3.0f); break;
                        case 2: options.ScreenAspectRatio.Initialise(16.0f, 9.0f); break;
                        default: options.ScreenAspectRatio.Initialise(0.0f, 0.0f); break;
                        }
                        options.MeshDetail = ConvertFloatToVideoOptionQuality(MeshDetail);
                        options.TextureDetail = ConvertFloatToVideoOptionQuality(TextureDetail);
                        options.ShadowQuality = ConvertFloatToVideoOptionQuality(ShadowDetail);
                        options.EffectsQuality = ConvertFloatToVideoOptionQuality(EffectsDetail);
                        options.BitsPerPixel = GetDisplayModes()[Resolution].BitsPerPixel;
                        options.ScreenResolution = GetDisplayModes()[Resolution].Dimensions;
                        CArray<CDisplayModeDesc> modes;
                        CDefPointer<const CConfigOptionsDefaultsDef> pdefaults = GetConfigOptionsDefaultsDef();
                        C2DExtentsI min_size(1024, 768);
                        if (!pdefaults.IsNull())
                            min_size.Initialise(pdefaults->MinResolutionWidth, pdefaults->MinResolutionHeight);
                        GFGetSystemManager()->GetDisplayManager()->EnumerateDisplayModes(modes, min_size, C2DExtentsI(0x7fff, 0x7fff));
                        long refresh_rate = GetDisplayModes()[Resolution].RefreshRate;
                        if(false){} else for (CArray<CDisplayModeDesc>::iterator it = modes.begin(); it != modes.end(); ++it) {
                            CDisplayModeDesc mode = *it;
                            if (mode.Dimensions.X == options.ScreenResolution.X && mode.Dimensions.Y == options.ScreenResolution.Y && mode.BitsPerPixel == options.BitsPerPixel) {
                                if (abs(g_refreshRateOptions[RefreshRate] - mode.RefreshRate) < abs(g_refreshRateOptions[RefreshRate] - refresh_rate))
                                    refresh_rate = mode.RefreshRate;
                            }
                        }
                        options.RefreshRate = refresh_rate;
                        CArray<ESurfaceMultisampleType> anti_aliasing_modes;
                        GFGetSystemManager()->GetDisplayManager()->EnumerateAntiAliasingModes(anti_aliasing_modes);
                        options.Antialiasing = anti_aliasing_modes[Antialiasing];
                        options.VerticalSync = VerticalSyncEnabled;
                        CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().SetVideoOptions(options);
                        Save();
                    }
                }
            } else {
                NUISystem::CUIScreenUnitConverter::ResetDimensions();
                VideoChangesAccepted = true;
                if (DisplayDialogOnOptionsChanged) {
                    CThing* pHero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPPlayerCharacterThing();
                    if (IS_THING_ALIVE(pHero)) {
                        CTCInGameMenu* pInGameMenu = 0;
                        pHero->GetTC(&pInGameMenu);
                        if (pInGameMenu && pInGameMenu->IsOpen())
                            pInGameMenu->VideoOptionsChanged();
                    }
                }
            }
        }
    }
}
