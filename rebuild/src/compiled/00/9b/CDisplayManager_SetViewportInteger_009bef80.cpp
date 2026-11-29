// 009bef80 CDisplayManager::SetViewport
// Flags: default
// Leaf: ?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z
#define FABLE_RETAIL_PASS31_C2DBOXI_SETTL
#define FABLE_RETAIL_C2DBOXI_SETBR
#define FABLE_RETAIL_C2DBOXI_ACCESSORS
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_compiler.h"
#include "fable_assert.h"
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETVIEWPORT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_BOOL
#define FABLE_RETAIL_PASS31_RENDERCORE_VIEWPORT_NOTIFICATION
#include "stlport/fable_containers.h"
#include "engine/Direct3D9Types.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"

#include "engine/IDirect3D9.h"
void CDisplayManager::SetViewport(const C2DBoxI& box)
{
    C2DBoxI new_box;
    long surface_width=RenderTargetDimensions.X;
    long surface_height=RenderTargetDimensions.Y;
    FABLE_RETAIL_ASSERT(surface_width && surface_height);
    new_box.SetTLX(box.GetTLX() < 0 ? 0 : (box.GetTLX() > surface_width ? surface_width : box.GetTLX()));
    new_box.SetBRX(box.GetBRX() + 1 < 0 ? 0 : (box.GetBRX() + 1 > surface_width ? surface_width : box.GetBRX() + 1));
    new_box.SetTLY(box.GetTLY() < 0 ? 0 : (box.GetTLY() > surface_height ? surface_height : box.GetTLY()));
    new_box.SetBRY(box.GetBRY() + 1 < 0 ? 0 : (box.GetBRY() + 1 > surface_height ? surface_height : box.GetBRY() + 1));
    if (new_box.TLX == ViewportBox.TLX && new_box.TLY == ViewportBox.TLY && new_box.BRX == ViewportBox.BRX && new_box.BRY == ViewportBox.BRY)
        return;
    ViewportOffscreen = false;
    if (new_box.GetTLX() == 0 && new_box.GetBRX() == 0) {
        new_box.SetBRX(1);
        ViewportOffscreen = true;
    } else if (new_box.GetTLX() == surface_width && new_box.GetBRX() == surface_width) {
        new_box.SetTLX(surface_width - 1);
        ViewportOffscreen = true;
    }
    if (new_box.GetTLY() == 0 && new_box.GetBRY() == 0) {
        new_box.SetBRY(1);
        ViewportOffscreen = true;
    } else if (new_box.GetTLY() == surface_height && new_box.GetBRY() == surface_height) {
        new_box.SetTLY(surface_height - 1);
        ViewportOffscreen = true;
    }
    D3DViewport.X = new_box.GetTLX();
    D3DViewport.Y = new_box.GetTLY();
    D3DViewport.Width = new_box.GetBRX() - new_box.GetTLX();
    D3DViewport.Height = new_box.GetBRY() - new_box.GetTLY();
    D3DViewport.MinZ = 0.0f;
    D3DViewport.MaxZ = 1.0f;
    HRESULT ddrval = D3DDevice->SetViewport(&D3DViewport);
    if (ddrval >= 0) {
        ViewportBox = new_box;
        ViewportBoxFloat.TLX = (float)new_box.GetTLX();
        ViewportBoxFloat.TLY = (float)new_box.GetTLY();
        ViewportBoxFloat.BRX = (float)new_box.GetBRX();
        ViewportBoxFloat.BRY = (float)new_box.GetBRY();
    }
    if (PRenderManager)
        PRenderManager->OnPostViewportChanged();
    CShaderRenderManager::Get().OnPostViewportChanged();

}
