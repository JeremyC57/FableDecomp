// Leaf: ?LoadNewScene@CEngine@@AAEXABVCEngineInterpolationInfo@@@Z
// Flags: /Gr
#define FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINE_RENDER_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ENGINE_LOADSCENE_STRING_PASS30
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENTPARAMS_INTERPOLATIONINFO
#define FABLE_RETAIL_CENGINEINTERPOLATIONINFO_NESTED_SET
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETGRAPHICBANK
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_PROCESSLOADING_UNTIL
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_LOOKFOV
#define FABLE_RETAIL_CENGINECAMERA_SETGAMEWINDOW
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEngineInterpolationInfo.h"
class CDataInputStream;
#include "engine/CEngine.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineComponentRenderParams.h"
#include "engine/EGraphicBankNo.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CEnginePrimitiveOcclusionManager.h"
#include "engine/CEnginePrimitiveAttachmentManager.h"
#include "engine/CSystemManager.h"
#include "engine/CGraphicBankManager.h"
#include "engine/CGraphicDataBank.h"
#include "engine/GFGetTime.h"
#include "engine/NEngineInternal.h"

void CEngine::LoadNewScene(const CEngineInterpolationInfo& interpolation)
{
    using namespace NEngineInternal;
    if (NewSceneFlag)
        GPResourceManager->ChangeScene();
    if (GPPrimitiveOcclusionManager)
        GPPrimitiveOcclusionManager->StartNewScene();
    double start_time = GFGetTime();
    if (CurrentCamera)
        PreloadCameras.push_back(*CurrentCamera);
    CEngineCamera camera(false);
    C2DBoxF game_window(0.0f, 0.0f, 1.0f, 1.0f);
    camera.SetGameWindow(&game_window);
    if (GPPrimitiveAttachmentManager)
        GPPrimitiveAttachmentManager->UpdateSceneForPreload();

    CEngineComponent* timed_out_component = 0;
    bool timed_out = false;
    bool loading = true;
    for (unsigned long c_step = 0; loading; ++c_step) {
        GPResourceManager->FrameEnd(CEngineComponentParams());
        GFGetSystemManager()->GetGraphicBankManager()->FrameEnd();
        GPResourceManager->GetGraphicBank(MAIN_GRAPHIC_BANK_NO)->SetTexturePointersValidForFrames(0);
        float progress = float((GFGetTime() - start_time) / (NewSceneTimeOut > 0.01f ? NewSceneTimeOut : 0.01f));
        if (progress < 0.0f) progress = 0.0f;
        else if (progress > 1.0f) progress = 1.0f;
        CEngineComponentParams component_params;
        component_params.FrameInterpolation = interpolation.Current.WFInterpolate;
        component_params.InterpolationInfo = interpolation;
        component_params.FrameID = CurrentRenderFrame;
        component_params.SceneFilterFlags = SceneFilterFlags;
        component_params.OffWorldTickProcessFlag = true;
        loading = false;
        ActorsLoading = false;
        timed_out_component = 0;
        for (unsigned long c_camera = 0; c_camera < PreloadCameras.size(); ++c_camera) {
            camera.SetGameCamera(&PreloadCameras[c_camera]);
            camera.Process(false);
            for (CArray<CEngineComponent*>::iterator itr = EngineComponents.begin(); itr != EngineComponents.end(); itr++) {
                CEngineComponent* component = *itr;
                if (component->PeekSceneFilterFlags() & SceneFilterFlags) {
                    GPResourceManager->ProcessLoading(false, 0.0);
                    CEngineComponentLoadNewSceneParams params(component_params, camera, progress, NewSceneLoadFlags);
                    if (component->LoadNewScene(params)) {
                        loading = true;
                        timed_out_component = component;
                    }
                }
            }
        }
        GPResourceManager->GetGraphicBank(MAIN_GRAPHIC_BANK_NO)->SetTexturePointersValidForFrames(1);
        double elapsed = GFGetTime() - start_time;
        float max_time = NewSceneTimeOut;
        if (ActorsLoading)
            max_time += ActorAdditionalLoadTimeout;
        if (elapsed > max_time) {
            timed_out = true;
            break;
        }
    }
    double elapsed = GFGetTime() - start_time;
    if (timed_out) {
        CCharString timed_out_name("");
        if (timed_out_component) {
            timed_out_name = timed_out_component->GetConsoleEnableFunctionName();
            timed_out_name.Replace("Enable", "");
        }
        timed_out = true;
    }
    if (NewSceneFlag) {
        PreloadStats.LastFullPreloadTime = GFGetTime();
        PreloadStats.LastFullPreloadTimedOut = timed_out;
    }
    PreloadStats.LastFastPreloadTime = GFGetTime();
    PreloadStats.LastFastPreloadTimedOut = timed_out;
    NewSceneFlag = false;
    NewSceneLoadFlags = 2;
    CutscenePreloadFlag = false;
    CameraAngleChanged = false;
    NewSceneTimeOut = 0.0f;
    PreloadCameras.clear();
    PreloadedCameraPos = GPCamera->PeekCameraPos();
    PreloadedLookVector = GPCamera->PeekLookVector();
    OffWorldTickProcessInfo.ProcessTicksBehindAccumilator = 0.0f;
    OffWorldTickProcessInfo.LastFrameTimeStamp = GFGetTime();
}
