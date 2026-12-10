// Behaviour test for CShaderRenderManager::UpdateAmbient (0x00989760), compiled from the row itself over the shared headers: the ambient
// colour (R, G, B) with alpha forced to 1.0 goes to the device once, as one register at the current vertex-shader layout's Ambient offset
// (range +0x28, Offset +0x2C), and only the ambient flag (4) is cleared; the colour itself is not changed. Also checks the in-TU helpers:
// SetVSConstants sends nothing for a zero count, SetVSColourConstant passes its alpha_override through. Raw buffers carry the retail
// layout (CurrentVSConstantLayout +4, AmbientColour +0x1AC, D3DDevice +0x1D4, UpdateFlags +0x3D8); the device is a raw object whose
// vtable slot 0x178 / 4 (SetVertexShaderConstantF) is a recorder that copies the four floats it is handed.
// Replaces the HEAD test (FIX1 held fix, agentFIX1/runs/t3_tccfail), which was written against the CShaderRenderManagerUpdateAmbientView
// stand-in this row retires.
#include <stdio.h>
#include <string.h>
#define private public
#include "../src/compiled/00/98/CShaderRenderManager_UpdateAmbient_00989760.cpp"
#undef private

static int g_calls;
static unsigned g_start, g_count;
static float g_data[4];
static void* g_device;
static long __stdcall SetVertexShaderConstantF(void* device, unsigned start, const float* data, unsigned count)
{ ++g_calls; g_device = device; g_start = start; g_count = count; if (data && count) memcpy(g_data, data, sizeof(g_data)); return 0; }

template<class T> static T& At(void* base, unsigned off) { return *(T*)((char*)base + off); }
static int Fail(int n) { printf("FABLETLC_UPDATE_AMBIENT_BEHAVIOR FAIL %d\n", n); return 1; }

int main()
{
    static unsigned char manager[0x400];
    static unsigned char layout[0x80];
    static void* vtable[0x60];
    static void* device[1];
    vtable[0x178 / 4] = (void*)&SetVertexShaderConstantF; device[0] = vtable;
    At<void*>(manager, 4) = layout; At<long>(layout, 0x2C) = 13;
    At<void*>(manager, 0x1D4) = device;
    At<float>(manager, 0x1AC) = 0.25f; At<float>(manager, 0x1B0) = 0.5f; At<float>(manager, 0x1B4) = 0.75f;
    At<float>(manager, 0x1B8) = 7.0f;                       // past the colour: must not be read as alpha
    At<unsigned long>(manager, 0x3D8) = 0xFFFFFFFF;
    CShaderRenderManager* m = (CShaderRenderManager*)manager;

    m->UpdateAmbient();
    if (g_calls != 1 || g_device != device || g_start != 13 || g_count != 1) return Fail(1);
    if (g_data[0] != 0.25f || g_data[1] != 0.5f || g_data[2] != 0.75f || g_data[3] != 1.0f) return Fail(2);
    if (At<unsigned long>(manager, 0x3D8) != 0xFFFFFFFB) return Fail(3);
    if (At<float>(manager, 0x1AC) != 0.25f || At<float>(manager, 0x1B0) != 0.5f || At<float>(manager, 0x1B4) != 0.75f) return Fail(4);

    At<unsigned long>(manager, 0x3D8) = 4;                   // only the ambient flag: cleared to zero
    m->UpdateAmbient();
    if (g_calls != 2 || At<unsigned long>(manager, 0x3D8) != 0) return Fail(5);

    float row[4] = { 1.0f, 2.0f, 3.0f, 4.0f };
    m->SetVSConstants(5, row, 0);                            // zero count: nothing sent
    if (g_calls != 2) return Fail(6);
    m->SetVSColourConstant(9, *(const CRGBFloatColour*)&At<float>(manager, 0x1AC), 0.125f);
    if (g_calls != 3 || g_start != 9 || g_count != 1 || g_data[3] != 0.125f || g_data[0] != 0.25f) return Fail(7);

    printf("FABLETLC_UPDATE_AMBIENT_BEHAVIOR PASS\n");
    return 0;
}
