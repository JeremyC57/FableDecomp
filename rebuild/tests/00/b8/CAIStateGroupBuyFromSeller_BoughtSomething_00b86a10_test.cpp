// Behaviour test for 0x00B86A10 CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer: the renderer keeps the address of the texture
// CDisplayManager::CopyBackBufferToTexture returns (self-contained model; the pass pattern is the landed catalog one).
#include <cstdio>

class CTexture { public: int Id; };
static CTexture g_backBufferCopy = { 77 };
static int g_copies = 0;
class CDisplayManager { public: CTexture& CopyBackBufferToTexture() { ++g_copies; return g_backBufferCopy; } };
static CDisplayManager g_displayManager;
namespace NEngineInternal { CDisplayManager* GPDisplayManager = &g_displayManager; }
class CEngineScreenEffectDisplacementRenderer {
public:
    void* vftable; long pad4; long pad8;
    CTexture* BackBufferCopyTexture;                      // +0x0c
    void CaptureBackBuffer() { BackBufferCopyTexture = &NEngineInternal::GPDisplayManager->CopyBackBufferToTexture(); }
};

int main()
{
    CEngineScreenEffectDisplacementRenderer r; r.BackBufferCopyTexture = 0;
    r.CaptureBackBuffer();
    if (r.BackBufferCopyTexture != &g_backBufferCopy || r.BackBufferCopyTexture->Id != 77 || g_copies != 1
        || (char*)&r.BackBufferCopyTexture - (char*)&r != 0xc) { std::printf("BAD\n"); return 1; }
    std::printf("BOUGHT_OK\n");
    return 0;
}
