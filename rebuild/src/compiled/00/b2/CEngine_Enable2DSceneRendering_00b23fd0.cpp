// CEngine::Enable2DSceneRendering(bool) -- clear bit 2 of the scene-rendering flag word at +0xb8, then set it again when enabling
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23FD0, length 33 bytes.
// Callees: none. Shape: `flags &= ~2` is stored before the branch and `flags |= 2` stored again on the enable path (the register copy is reused). The
// retail flag word sits at +0xb8 (the landed Is3DSceneRenderingEnabled @ 0x00B23FC0 reads bit 0 there); Ego_r.pdb's CEngine has WorldFramesPerSecond at
// that offset, so engine/CEngine.h cannot be included and the word is modelled locally.
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CIEngine (its engine header under the landed
// define block below, copied from the landed includer 00/b2/CIEngine_UpdateDebugOverlay_00b23620.cpp). CEngine stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"

class CEngine : public CIEngine  {
    unsigned char _pad_0xc[0xb8 - 0xc];   // NF484: the derived model's bytes from the end of its bases
 public:
    unsigned long m_sceneRenderFlags;              // +0xb8: bit 0 = 3D scene, bit 1 = 2D scene
    void Enable2DSceneRendering(bool enable);
};

void CEngine::Enable2DSceneRendering(bool enable)
{
    m_sceneRenderFlags &= ~2;
    if (enable)
        m_sceneRenderFlags |= 2;
}