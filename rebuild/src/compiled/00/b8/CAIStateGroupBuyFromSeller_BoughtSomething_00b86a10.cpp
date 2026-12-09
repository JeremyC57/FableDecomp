// CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer() -- keep the display manager's back-buffer copy texture for the displacement pass
// Leaf: ?CaptureBackBuffer@CEngineScreenEffectDisplacementRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B86A10, length 19 bytes (+ int3 padding):
//   push esi ; mov esi,ecx ; mov ecx,[NEngineInternal::GPDisplayManager] ; call CDisplayManager::CopyBackBufferToTexture ; mov [esi+0Ch],eax ; pop esi ; ret
// Identity (DEF77, RN76-1): Ego_r.pdb 0x00A2D560 / FableWin.pdb 0x02DBA910 ?CaptureBackBuffer@CEngineScreenEffectDisplacementRenderer@@AAEXXZ. The
//   Ego_r body at 0x00A2D560 is this body; it is the sixth of the seven callers of CopyBackBufferToTexture in both images (address order),
//   and the donor order SetupShadowHWAsDepthBuffer 0x00A2D550 / CaptureBackBuffer 0x00A2D560 is retail 0x00B86A00 / 0x00B86A10. +0xC is
//   BackBufferCopyTexture (Ego_r.pdb layout). The row was landed under the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething with
//   the stand-ins g_buyHost_b86a10 (0x01436E1C) and FableBuyHelper_b86a10 (0x009BF5E0).
// Callee: 0x009BF5E0 ?CopyBackBufferToTexture@CDisplayManager@@QAEAAVCTexture@@XZ (Ego_r.pdb + FableWin.pdb; engine/CDisplayManager.h, opt-in _BACKSCREEN).
// Global: 0x01436E1C ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A (Ego_r.pdb + FableWin.pdb). Not the global-scope GPDisplayManager
//   (0x013B8390) that engine/CDisplayManager.h declares under another opt-in.
// Layout: engine/CEngineScreenEffectDisplacementRenderer.h retail _MEMBERS branch; the private method through the opt-in _CAPTUREBACKBUFFER.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_BACKSCREEN
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_CAPTUREBACKBUFFER
#include "engine/CDisplayManager.h"
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }   // 0x01436E1C

void CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer()
{
    BackBufferCopyTexture = &NEngineInternal::GPDisplayManager->CopyBackBufferToTexture();
}
