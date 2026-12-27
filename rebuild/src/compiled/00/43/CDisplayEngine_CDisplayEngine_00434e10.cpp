// CDisplayEngine::CDisplayEngine(const CDisplayEngineInit&) -- takes the managers and banks of the parameters; camera, letter box and screen fade in their first state
// Leaf: ??0CDisplayEngine@@QAE@ABVCDisplayEngineInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00434E10, 334 bytes, thiscall, `ret 4`; stores the class table 0x01231574. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CCamera::CCamera(const C3DVector&, const C3DVector&, float, bool) 0x00A0BF20.
// Shape: the constructors of the letter box and of the screen fade are expanded (Active, both timers, both flags, the colour 0, 0, 0, 255); the last six
// members are set in the body. The header has pointers where the class records have references, hence the casts from the const pointers of the parameters.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCAMERA_TARGET_CTOR
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR
#define FABLE_RETAIL_CDISPLAYENGINE_VTABLE
#include "engine/CDisplayEngine.h"
#include "engine/CDisplayEngineInit.h"

CDisplayEngine::CDisplayEngine(const CDisplayEngineInit& init)
    : EnginePreloadFlags(1), Component(const_cast<CMainGameComponent*>(init.Component)), PlayerManager(const_cast<CPlayerManager*>(init.PlayerManager)),
      DefinitionManager(const_cast<CGameDefinitionManager*>(init.DefinitionManager)), EngineGraphicBank(const_cast<CGraphicDataBank*>(init.MainGraphicBank)),
      MeshBank(init.MeshBank), Engine3D(0), Camera(C3DVector(0.0f, 0.0f, 4.0f), C3DVector(1.0f, 0.0f, 0.0f), 0.25f, false), DrawGame(true),
      ScreenFadeOutLocked(false), DrawMemoryUse(false), DrawDebugPage(0), InitialFadeActive(false), TimeSinceFadeStarted(0.0f)
{
    InitialFadeReadynessCount = 30;
    ScreenFadeDuration = -1.0f;
    World = const_cast<CWorld*>(init.World);
    OldGammaRamp = 0.0f;
    PreparePrimitives = true;
    GammaRamp = 1.0f;
}
