// Leaf: ?ChangeMaxTextureSize@CMainGameComponent@@QAEXJ@Z
// CMainGameComponent::ChangeMaxTextureSize(long size) -- clamp the global maximum texture width / height to the requested size and the display's limits, re-initialise the graphics, and pass the size on to the two texture-owning subsystems (+0x28, +0x24)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004179EE, length 106 bytes. Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)`.
// Callees: CMainGameComponent::InitGraphics @ 0x00416C8A (its bool result dropped), the subsystems' size setters @ 0x00434DD0 / 0x0049D840
//   (both empty in retail). Globals: the render manager 0x013B8384 (its D3DCAPS9: +0x3ab0 width limit, +0x3ab4 height limit), the
//   clamped maxima 0x013B7D60 (height) and 0x013B7D64 (width).
// Shape: an explicit `Min<unsigned long>(size, caps->X)` over a reference-returning min (`b < a ? b : a`) with SIGNED operands: both
//   arguments become converted temporaries (one in the 4-byte frame local, one in the dead `size` argument slot) and the result is
//   picked by address (`lea ; jb ; lea ; mov ecx,[ecx]`); the unsigned compare is `jb`.
#define FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES
#include "engine/CDisplayEngine.h"
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_DISPLAYCHANGES
#include "engine/CWorld.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template <class T> inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
struct CDisplayCaps {                             // a view of CRenderManager: CRenderManagerCore::D3DDeviceCaps (+0x3a58, _D3DCAPS9)
    unsigned char _pad[0x3ab0];
    long          MaxTextureWidth;                 // +0x3ab0
    long          MaxTextureHeight;                // +0x3ab4
};
class CRenderManager;
extern CRenderManager* GPRenderManager;             // 0x013B8384
extern unsigned long GMaxTextureHeight;            // 0x013B7D60
extern unsigned long GMaxTextureWidth;            // 0x013B7D64
class CMainGameComponent { public:
    unsigned char   _pad00[0x24];
    CWorld*         PWorld;                         // +0x24
    CDisplayEngine* PDisplayEngine;                         // +0x28
    void ChangeMaxTextureSize(long size);
protected:
    bool InitGraphics();   // 0x00416C8A
};
void CMainGameComponent::ChangeMaxTextureSize(long size)
{
    GMaxTextureHeight = Min<unsigned long>(size, ((CDisplayCaps*)GPRenderManager)->MaxTextureHeight);
    GMaxTextureWidth = Min<unsigned long>(size, ((CDisplayCaps*)GPRenderManager)->MaxTextureWidth);
    InitGraphics();
    PDisplayEngine->ChangeMaxTextureSize(size);
    PWorld->ChangeMaxTextureSize(size);
}