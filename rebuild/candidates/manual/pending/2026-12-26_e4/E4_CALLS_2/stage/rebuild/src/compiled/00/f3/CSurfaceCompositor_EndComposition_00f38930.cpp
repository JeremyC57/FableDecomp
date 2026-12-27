// Leaf: ?EndComposition@CSurfaceCompositor@@QAEXXZ
// CSurfaceCompositor::EndComposition() -- finish an off-screen composition: point rendering back at the back buffer, detach the compositor's render target, end the frame's rendering unless it was already in progress when the composition began, clear the composing flag, restore the captured render states and the saved render window
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F38930, length 83 bytes.
// Callees: GFGetSystemManager @ 0x009A4EC0 (twice), CDisplayManager::SetRenderTargetAsBackScreen @ 0x009BF220
// (result dropped), CRenderTarget::DetachTarget @ 0x00A10E10, CDisplayManager::EndRender @ 0x009BEF50,
// CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 (on the global @ 0x013CB508),
// CRenderManagerCore::SetAWindow(const C2DBoxF&) @ 0x00A0AA80.
// Shape: the display manager (system +0x60) and its render manager core (+8) are both fetched up front through
// two GFGetSystemManager calls and kept in edi/ebx; `add esi,18h ; push esi` for the saved window, `ret`.
// Model: PDB CSystemManager (+0x60 PDisplayManager) / CDisplayManager (+8 PRenderManager); the compositor's own
// fields (+8 composing flag, +9 was-rendering flag, +0x10 render target, +0x18 saved window) are descriptive.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_GETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_BACKSCREEN
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_RESTORE_OPEN_FIRST
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#include "fable_string.h"
#include "engine/CSystemManager.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CSurfaceCompositor.h"

void CSurfaceCompositor::EndComposition()
{
    CDisplayManager* display = GFGetSystemManager()->GetDisplayManager();
    CRenderManager& core = GFGetSystemManager()->GetDisplayManager()->GetRenderManager();
    display->SetRenderTargetAsBackScreen();
    RenderTarget->DetachTarget();
    if (!WasRendering)
        display->EndRender();
    StateCaptureBlock.Restore();
    core.SetAWindow(OldWindow);
}
