// Behaviour test of 0x00B54100, run on the object of the row: the place and the weight go to the shader, the settings that are out of date are sent, then the rain is drawn as strong as it falls
#define ROW "00b54100"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CShaderRenderManager; class CRenderManager; namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; extern CRenderManager* GPRenderManager; }
class CEngineWeatherRenderer;
class C3DVector;
class CShaderRenderManager;
class CRenderManagerCore;
class CRenderManager;
class CEngineWeatherRenderer { private: void RenderRainBox(C3DVector const & a0);  friend int __cdecl ::main(); };
class CShaderRenderManager { private: void UpdateCameraPos(); private: void UpdateCombinedProjectionTransform(); public: void ResetWorldTransform(); private: void UpdateLocalisedSphereMapping(); private: void UpdateWorldSpaceLighting(); private: void UpdateObjectSpaceLighting(unsigned long a0); private: void UpdateLightGlobals(); private: void UpdateFogColour(); private: void UpdateAmbient(); private: void UpdateObjectSpaceFogTransform(); private: void UpdateWorldSpaceFogTransform(); private: void UpdateObjectSpaceTextureTransform(); private: void UpdateWorldSpaceTextureTransform(); private: void UpdateBoneTransform(); private: void UpdatePixelShaderConstants(); private: void UpdatePixelShader(); private: void SetVSConstants(long a0, void const * a1, unsigned long a2); public: void SetUserVertexShaderConstant(unsigned long a0, float a1, float a2, float a3, float a4);  friend int __cdecl ::main(); };
class CRenderManagerCore { public: void DrawCurrentBuffersAsIndexedTris(unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);  friend int __cdecl ::main(); };
void CShaderRenderManager::UpdateCameraPos() { Did('7', (long)this); }
void CShaderRenderManager::UpdateCombinedProjectionTransform() { Did('6', (long)this); }
void CShaderRenderManager::ResetWorldTransform() { Did('X'); }
void CShaderRenderManager::UpdateLocalisedSphereMapping() { Did('X'); }
void CShaderRenderManager::UpdateWorldSpaceLighting() { Did('X'); }
void CShaderRenderManager::UpdateObjectSpaceLighting(unsigned long a0) { Did('X'); }
void CShaderRenderManager::UpdateLightGlobals() { Did('5', (long)this); }
void CShaderRenderManager::UpdateFogColour() { Did('4', (long)this); }
void CShaderRenderManager::UpdateAmbient() { Did('3', (long)this); }
void CShaderRenderManager::UpdateObjectSpaceFogTransform() { Did('X'); }
void CShaderRenderManager::UpdateWorldSpaceFogTransform() { Did('X'); }
void CShaderRenderManager::UpdateObjectSpaceTextureTransform() { Did('X'); }
void CShaderRenderManager::UpdateWorldSpaceTextureTransform() { Did('X'); }
void CShaderRenderManager::UpdateBoneTransform() { Did('X'); }
void CShaderRenderManager::UpdatePixelShaderConstants() { Did('2', (long)this); }
void CShaderRenderManager::UpdatePixelShader() { Did('1', (long)this); }
void CShaderRenderManager::SetVSConstants(long a0, void const * a1, unsigned long a2) { Did('V', (long)this, a0, (long)a1, a2); }
void CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3) { Did('T', a0, a1, a2, a3); if ((long)this != 0x900) ++g_bad; }
CRenderManager * NEngineInternal::GPRenderManager;
void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long a0, float a1, float a2, float a3, float a4) { Did('U', (long)this, a0, (long)a1, (long)a2); Did('u', (long)a3, (long)a4); }
CShaderRenderManager * NEngineInternal::GPShaderRenderManager;
int main()
{
    static long self[0x200], sm[0x100], core[0x60], c4[12]; NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)sm; NEngineInternal::GPRenderManager = (CRenderManager*)0x900; sm[1] = (long)core; core[2] = 60; core[0x50] = (long)c4; core[0x51] = (long)(c4 + 12); F(self, 0x148) = 9; F(self, 0x5c8) = 0.75f; float at[3] = { 1, 2, 3 }; long m = (long)sm;
    CEngineWeatherRenderer* e = (CEngineWeatherRenderer*)self; const C3DVector& pos = *(const C3DVector*)at; (Dirty(), e)->RenderRainBox(pos); WAS 'U', m, 0, 1, 2); WAS 'u', 3, 9); WAS 'T', 0, 3 * 512 / 4, 0, 3 * 256 / 4); END;
    static const long bit[7] = { 1, 2, 4, 0x20000, 0x400, 0x80, 8 }; for (int i = 0; i < 7; ++i) { sm[0xf6] = bit[i]; (Dirty(), e)->RenderRainBox(pos); WAS 'U', m, 0, 1, 2); WAS 'u', 3, 9); if (i == 2) WAS 'V', m, 60, (long)c4, 3); WAS '1' + i, m); WAS 'T', 0, 3 * 512 / 4, 0, 3 * 256 / 4); END; }
    sm[0xf6] = ~(1 | 2 | 4 | 0x20000 | 0x400 | 0x80 | 8); F(self, 0x5c8) = 0.25f; (Dirty(), e)->RenderRainBox(pos); WAS 'U', m, 0, 1, 2); WAS 'u', 3, 9); WAS 'T', 0, 1 * 512 / 4, 0, 1 * 256 / 4); END; sm[0xf6] = 4; core[0x51] = (long)(c4 + 4); (Dirty(), e)->RenderRainBox(pos); WAS 'U', m, 0, 1, 2); WAS 'u', 3, 9); WAS 'V', m, 60, (long)c4, 1); WAS '3', m); WAS 'T', 0, 1 * 512 / 4, 0, 1 * 256 / 4); END; sm[0xf6] = -1; core[0x51] = (long)c4; (Dirty(), e)->RenderRainBox(pos); WAS 'U', m, 0, 1, 2); WAS 'u', 3, 9); WAS 'V', m, 60, (long)(core + 0x50), 0); for (int k = 0; k < 7; ++k) WAS '1' + k, m); WAS 'T', 0, 1 * 512 / 4, 0, 1 * 256 / 4); END;
    if (g_bad) { printf("00b54100 FAIL\n"); return 1; }
    printf("00b54100_TEST PASS\n");
    return 0;
}
