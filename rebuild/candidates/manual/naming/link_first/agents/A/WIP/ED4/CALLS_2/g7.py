"""E4_CALLS_2, part 7: three members of CDisplayManager on the shared class (own names and InitVirtualPixels / SetViewport / GD3DFormats)"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('009bf160','009bf220','009be8f0')
H=lambda *x: ''.join('#define FABLE_RETAIL_%s\n'%d for d in ('CDISPLAYMANAGER',)+x+('CSURFACE','CSURFACE_BITMAP','CSURFACE_ASSIGN','CSURFACE_GETD3DSURFACE','CTEXTURE','CPIXELFORMAT','CPIXELFORMAT_SIGNED','C2DBOXI','C2DBOXI_CTORS','CCHARSTRING','SCOPED_PTR'))+'#include "engine/C2DExtentsI.h"\n#include "engine/CPixelFormat.h"\n#include "engine/Direct3DSurface9.h"\n#include "engine/IDirect3DDevice9.h"\n#include "engine/CDisplayManager.h"\n'
def put(a,head,body):
    t,n=rd(path(a)); wr(path(a),head+body,n)
put('009be8f0','''// CDisplayManager::IsValidTextureFormat(const CPixelFormat& format) -- ask Direct3D whether a texture of this format can be made on the current display mode
// Leaf: ?IsValidTextureFormat@CDisplayManager@@QAE_NABVCPixelFormat@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE8F0, 53 bytes. The table is ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40.
''',H('CDISPLAYMANAGER_ISVALIDTEXTUREFORMAT','VOLUME_SERIALIZATION_PASS30').replace('#include "engine/CDisplayManager.h"','#include "engine/IDirect3D9.h"\n#include "engine/CDisplayManager.h"')+'''
bool CDisplayManager::IsValidTextureFormat(const CPixelFormat& format)
{
    return D3D->CheckDeviceFormat(D3DDeviceCaps.AdapterOrdinal, D3DDeviceCaps.DeviceType, CurrentMode.Format, 0, D3DRTYPE_TEXTURE, format.GetAsD3DPixelFormat()) >= 0;
}
''')
put('009bf160','''// CDisplayManager::SetRenderTarget(CRenderTarget& target) -- render into the target's surface and depth buffer, with a viewport of the whole surface
// Leaf: ?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BF160, 178 bytes. Callees: CSurface::operator= , CSurface::GetDimensions, CDisplayManager::InitVirtualPixels 0x009BE980, SetViewport 0x009BEF80;
//   IDirect3DDevice9::SetRenderTarget and SetDepthStencilSurface.
''',H('CDISPLAYMANAGER_SETRENDERTARGET','CDISPLAYMANAGER_SETVIEWPORT','CDISPLAYMANAGER_INITVIRTUALPIXELS').replace('#include "engine/CDisplayManager.h"','#include "engine/CRenderTarget.h"\n#include "engine/CDisplayManager.h"')+'''
bool CDisplayManager::SetRenderTarget(CRenderTarget& target)
{
    RenderTargetSurface = *target.GetPRenderToSurface();
    RenderTargetDepthBuffer = *target.GetPZBuffer();
    RenderTargetDimensions = RenderTargetSurface.GetDimensions();
    InitVirtualPixels();

    IDirect3DSurface9* depthSurface = 0;
    if (target.GetPZBuffer() != 0)
        depthSurface = target.GetPZBuffer()->GetD3DSurface();
    if (D3DDevice->SetRenderTarget(0, RenderTargetSurface.GetD3DSurface()) >= 0) {
        if (D3DDevice->SetDepthStencilSurface(depthSurface) >= 0) {
            SetViewport(C2DBoxI(0, 0, RenderTargetDimensions.X, RenderTargetDimensions.Y));
            return true;
        }
    }
    return false;
}
''')
put('009bf220','''// CDisplayManager::SetRenderTargetAsBackScreen() -- render into the back buffer and its depth buffer again, with a viewport of the whole surface
// Leaf: ?SetRenderTargetAsBackScreen@CDisplayManager@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BF220. Callees as CDisplayManager::SetRenderTarget 0x009BF160.
''',H('CDISPLAYMANAGER_BACKSCREEN','CDISPLAYMANAGER_SETVIEWPORT','CDISPLAYMANAGER_INITVIRTUALPIXELS')+'''
bool CDisplayManager::SetRenderTargetAsBackScreen()
{
    RenderTargetSurface = BackBufferSurface;
    RenderTargetDepthBuffer = DepthBufferSurface;
    RenderTargetDimensions = RenderTargetSurface.GetDimensions();
    InitVirtualPixels();

    if (D3DDevice->SetRenderTarget(0, BackBufferSurface.GetD3DSurface()) >= 0) {
        if (D3DDevice->SetDepthStencilSurface(DepthBufferSurface.GetD3DSurface()) >= 0) {
            SetViewport(C2DBoxI(0, 0, RenderTargetDimensions.X, RenderTargetDimensions.Y));
            return true;
        }
    }
    return false;
}
''')
