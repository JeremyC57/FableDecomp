// Behaviour test for CShaderRenderManager::UpdateCombinedProjectionTransform (0x00988A50), compiled from the row itself over the shared
// headers, on both arms of the shared AlignedSetMultiply (GEnableSIMD set: the retail-asm SSE kernel GF_SSE_MATRIX_MULTIPLY; clear: the
// x87 element loop): CombinedProjectionMatrix = Projection x View x World (AlignedSetMultiplyTransposed(a, b) stores b x a), uploaded
// once as 4 registers at the current vertex-shader layout's CombinedProjectionMatrix offset (+0x74 range, Offset +4) straight from the
// member, and only the combined-projection flag (0x80) is cleared. World / view / projection are not changed. Small integer entries keep
// every product and sum exact on both arms. Raw buffers carry the retail layout (CurrentVSConstantLayout +4, D3DDevice +0x1D4,
// WorldMatrix +0x1F0, ViewMatrix +0x230, ProjectionMatrix +0x270, CombinedProjectionMatrix +0x2F0, UpdateFlags +0x3D8); the device is a
// raw object whose vtable slot 0x178 / 4 (SetVertexShaderConstantF) is a recorder.
#include <stdio.h>
#include <string.h>
#define private public
#include "../src/compiled/00/98/CShaderRenderManager_UpdateCombinedProjectionTransform_00988a50.cpp"
#undef private

bool GEnableSIMD;
static int g_calls;
static unsigned g_start, g_count;
static const float* g_data;
static void* g_device;
static long __stdcall SetVertexShaderConstantF(void* device, unsigned start, const float* data, unsigned count)
{ ++g_calls; g_device = device; g_start = start; g_data = data; g_count = count; return 0; }

template<class T> static T& At(void* base, unsigned off) { return *(T*)((char*)base + off); }
static int Fail(int n) { printf("FABLETLC_UPDATE_COMBINED_PROJECTION_BEHAVIOR FAIL %d\n", n); return 1; }
static void Mul(float out[4][4], const float a[4][4], const float b[4][4])
{ for (int r = 0; r < 4; ++r) for (int c = 0; c < 4; ++c) out[r][c] = a[r][0] * b[0][c] + a[r][1] * b[1][c] + a[r][2] * b[2][c] + a[r][3] * b[3][c]; }

static int Run(bool simd)
{
    static __declspec(align(16)) unsigned char manager[0x400];
    static unsigned char layout[0x80];
    static void* vtable[0x60];
    static void* device[1];
    memset(manager, 0, sizeof(manager)); memset(layout, 0, sizeof(layout));
    vtable[0x178 / 4] = (void*)&SetVertexShaderConstantF; device[0] = vtable;
    At<void*>(manager, 4) = layout; At<long>(layout, 0x78) = 21;
    At<void*>(manager, 0x1D4) = device;
    At<unsigned long>(manager, 0x3D8) = 0xFFFFFFFF;
    float* world = &At<float>(manager, 0x1F0); float* view = &At<float>(manager, 0x230); float* proj = &At<float>(manager, 0x270);
    for (int i = 0; i < 16; ++i) { world[i] = (float)((i * 3) % 7 - 3); view[i] = (float)((i * 5) % 9 - 4); proj[i] = (float)((i * 7) % 5 - 2); }
    float vw[4][4], expect[4][4], keepWorld[16];
    memcpy(keepWorld, world, sizeof(keepWorld));
    Mul(vw, (const float(*)[4])view, (const float(*)[4])world);
    Mul(expect, (const float(*)[4])proj, (const float(*)[4])vw);
    GEnableSIMD = simd; g_calls = 0;
    ((CShaderRenderManager*)manager)->UpdateCombinedProjectionTransform();
    const float* combined = &At<float>(manager, 0x2F0);
    if (memcmp(combined, expect, sizeof(expect)) != 0) return 1;
    if (g_calls != 1 || g_device != device || g_start != 21 || g_count != 4 || g_data != combined) return 2;
    if (At<unsigned long>(manager, 0x3D8) != 0xFFFFFF7F) return 3;
    if (memcmp(world, keepWorld, sizeof(keepWorld)) != 0) return 4;
    return 0;
}

int main()
{
    int r = Run(true);
    if (r) return Fail(10 + r);
    r = Run(false);
    if (r) return Fail(20 + r);
    printf("FABLETLC_UPDATE_COMBINED_PROJECTION_BEHAVIOR PASS\n");
    return 0;
}
