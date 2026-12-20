// CEngineWaterRenderer::DeleteConstantBuffers() behaviour (0x00B6D4B0): both foreground index buffers, then the foreground texture
// vertex buffer, are uninitialised in that order. Standalone structural model of the retail layout (+0x0c, +0x20 index buffers of 0x14
// bytes, +0x34 vertex buffer); the model classes carry test-only names (the shared headers hold the real classes).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstddef>

static int g_n = 0; static const void* g_this[3]; static int g_kind[3];
struct TestIndexBuffer { unsigned char _body[0x14]; void Uninitialise() { g_this[g_n] = this; g_kind[g_n++] = 1; } };
struct TestVertexBuffer { unsigned char _body[0x34]; void Uninitialise() { g_this[g_n] = this; g_kind[g_n++] = 2; } };
struct TestWaterRenderer { unsigned char _pad0[0x0c]; TestIndexBuffer ForegroundIndexBuffers; TestIndexBuffer ForegroundTextureIndexBuffers;
    TestVertexBuffer ForegroundTextureVertexBuffers;
    void DeleteConstantBuffers() { ForegroundIndexBuffers.Uninitialise(); ForegroundTextureIndexBuffers.Uninitialise(); ForegroundTextureVertexBuffers.Uninitialise(); } };
int main()
{
    TestWaterRenderer* r = (TestWaterRenderer*)std::malloc(sizeof(TestWaterRenderer)); std::memset(r, 0xee, sizeof(*r));
    r->DeleteConstantBuffers();
    bool ok = g_n == 3 && g_kind[0] == 1 && g_kind[1] == 1 && g_kind[2] == 2
        && g_this[0] == (const unsigned char*)r + 0x0c && g_this[1] == (const unsigned char*)r + 0x20 && g_this[2] == (const unsigned char*)r + 0x34
        && offsetof(TestWaterRenderer, ForegroundTextureVertexBuffers) == 0x34;
    std::free(r);
    if (!ok) { std::printf("DESTVAL_FAIL\n"); return 1; }
    std::printf("DESTVAL_OK\n"); return 0;
}
