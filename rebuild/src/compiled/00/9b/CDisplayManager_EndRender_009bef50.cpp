// CDisplayManager::EndRender() -- close the render manager's frame, end the device scene and, when that succeeds, clear Rendering / CanBeginRender
// Leaf: ?EndRender@CDisplayManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BEF50, thiscall, plain `ret`. CRenderManagerCore::EndRender 0x00A0B520 on PRenderManager (+0x08),
//   then IDirect3DDevice9::EndScene (slot 42, +0xA8) on D3DDevice (+0x58); on a non-negative HRESULT Rendering (+0x214) and
//   CanBeginRender (+0x215) are cleared.
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the CDisplayManagerEndRenderView stand-in (and its
//   CRenderManagerCore / FableDisplayDevice models) replaced by engine/CDisplayManager.h, engine/CRenderManager.h and
//   engine/IDirect3DDevice9.h, in the form of the landed sibling 0x009BEF20 BeginRender (NF139). Defined on the real class in the
//   Ego_r.pdb / FableWin.pdb spelling ?EndRender@CDisplayManager@@QAEXXZ, which the header declares (0x009BEF50) and the table already binds
//   to this address (witness 0x00F38930). Was ?EndRender@CDisplayManagerEndRenderView@@QAEXXZ.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#include "fable_compiler.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"

void CDisplayManager::EndRender()
{
    PRenderManager->EndRender();
    if (D3DDevice->EndScene() >= 0)
    {
        Rendering = false;
        CanBeginRender = false;
    }
}
