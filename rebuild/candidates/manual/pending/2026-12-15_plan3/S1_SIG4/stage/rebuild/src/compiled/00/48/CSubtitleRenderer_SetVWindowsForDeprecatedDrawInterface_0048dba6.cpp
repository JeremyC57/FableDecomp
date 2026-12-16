// Leaf: ?SetVWindowsForDeprecatedDrawInterface@CSubtitleRenderer@@QAEXABVC2DBoxF@@0@Z
#pragma optimize("s",on)
#include "engine/C2DBoxF.h"

class CSubtitleRenderer { public:
    int pad0;         // +0x00
    C2DBoxF vwin0;    // +0x04
    C2DBoxF vwin1;    // +0x14
    void SetVWindowsForDeprecatedDrawInterface(const C2DBoxF& a, const C2DBoxF& b);
};

// Naming (N3 S1_SIG4): Ego_r + FableWin ?SetVWindowsForDeprecatedDrawInterface@CSubtitleRenderer@@QAEXABVC2DBoxF@@0@Z (the shared C2DBoxF, 4 floats).
void CSubtitleRenderer::SetVWindowsForDeprecatedDrawInterface(const C2DBoxF& a, const C2DBoxF& b)
{
    this->vwin0 = a;
    this->vwin1 = b;
}