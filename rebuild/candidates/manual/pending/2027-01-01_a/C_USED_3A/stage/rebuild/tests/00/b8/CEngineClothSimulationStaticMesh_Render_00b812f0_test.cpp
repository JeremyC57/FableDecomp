// Behaviour test for 0x00B812F0: CEngineClothSimulationStaticMesh::Render(primitive, sub-primitive, pass)
// Two simulations: the fade of the transformed centre against the camera (near, half way, beyond), the interpolation set of the owner, the size of the position buffer and all arguments of the two calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, const void* primitive, const void* sub, int pass);
#pragma comment(linker, "/alternatename:@Function@20=?Render@CEngineClothSimulationStaticMesh@@QAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveStaticMesh@@W4ERenderPassType@@@Z")
extern "C" { char g_manager[0x1070]; void* g_managerPointer = g_manager; char g_camera[0x80]; void* g_cameraPointer = g_camera; char g_renderer[0x2f8]; void* g_rendererPointer = g_renderer; float g_info[28]; }
static char g_self[0xb4], g_owner[0xa0], g_primitive[0x2c], g_sub[0x24], g_mesh[0x38], g_cloth[2][0x14], g_program[2][0xc0], g_simulation[2][0x80]; static void *g_clothArray[4], *g_simulationArray[4]; static float g_buffer[4], g_fade; static int g_clothRenderer, g_index;
extern "C" void* __fastcall Buffer(void* self, void*, unsigned long size) { CHECK(self == &g_clothRenderer && size == 30UL + g_index); Log("buffer"); return g_buffer; }
extern "C" void __fastcall Prepare(void* self, void*, void* buffer, void* simulation, float interpolate, float fade) { CHECK(self == g_program[g_index] && buffer == g_buffer && simulation == g_simulation[g_index] && interpolate == 100.0f + 21 + 3 * 2 && fade > g_fade - 0.001f && fade < g_fade + 0.001f); Log("prepare"); }
extern "C" void __fastcall Draw(void* self, void*, void* simulation, void* cloth, void* primitive, void* sub, void* owner, void* transform, int pass, bool block) { CHECK(self == &g_clothRenderer && simulation == g_simulation[g_index] && cloth == g_cloth[g_index] && primitive == g_primitive && sub == g_sub && owner == g_owner && transform == g_owner + 0x70 && pass == 5 && block); Log("draw"); ++g_index; }
#pragma comment(linker, "/alternatename:?GetPositionBuffer@CEngineClothRenderer@@QAEPAVC4DVector@@K@Z=@Buffer@12")
#pragma comment(linker, "/alternatename:?PrepareForRendering@CParticleProgram@@QAEXPAVC4DVector@@AAVCParticleSimulation@@MM@Z=@Prepare@24")
#pragma comment(linker, "/alternatename:?RenderClothPrimitive@CEngineClothRenderer@@QAEXABVCParticleSimulation@@ABVC3DClothPrimitive@@ABVC3DPrimitive2@@ABVCEngineSubPrimitiveMeshBase@@AAVCEngineInternalPrimitiveMeshBase@@ABVCMatrix3x4@@W4ERenderPassType@@_N@Z=@Draw@40")
#pragma comment(linker, "/alternatename:?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A=_g_info")
#pragma comment(linker, "/alternatename:?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A=_g_managerPointer")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_g_cameraPointer")
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_rendererPointer")
static void Run(float x, float fade) { At<float>(g_owner, 0x70 + 0x24) = x; g_fade = fade; g_index = 0; Function(g_self, 0, g_primitive, g_sub, 5); EXPECT("buffer prepare draw buffer prepare draw "); }
int main()
{
    int i; for (i = 0; i < 28; ++i) g_info[i] = 100.0f + i;
    At<float>(g_manager, 0x1060) = 10.0f; At<float>(g_manager, 0x1064) = 0.5f; At<float>(g_manager, 0x1068) = 2.0f; At<float>(g_camera, 0x54) = 1.0f; At<float>(g_camera, 0x58) = 2.0f; At<float>(g_camera, 0x5c) = 3.0f;   // the fade begins 10 away and ends 20 away
    At<void*>(g_self, 0xc) = g_simulationArray; At<void*>(g_self, 0x10) = g_simulationArray + 4; At<void*>(g_self, 0xa8) = g_mesh; At<void*>(g_self, 0xb0) = g_owner; At<void*>(g_primitive, 0x20) = g_clothArray; At<void*>(g_primitive, 0x24) = g_clothArray + 4; At<void*>(g_sub, 0xc) = g_owner;
    for (i = 0; i < 2; ++i) { g_simulationArray[2 * i] = g_simulation[i]; g_clothArray[2 * i] = g_cloth[i]; At<void*>(g_cloth[i], 4) = g_program[i]; At<long>(g_program[i], 0x20) = 20; At<long>(g_program[i], 0xbc) = 10 + i; }
    At<float>(g_mesh, 0x28) = 1.0f; At<float>(g_mesh, 0x2c) = 2.0f; At<float>(g_mesh, 0x30) = 3.0f;
    float* m = &At<float>(g_owner, 0x70); m[1] = 1.0f; m[5] = 1.0f; m[6] = 1.0f; m[10] = 1.0f; m[11] = 1.0f;                               // the axes change places: the centre (1, 2, 3) goes to (3 + x, 2, 3), the camera stands at (1, 2, 3)
    At<long>(g_owner, 0x2c) = 2; g_renderer[4] = 1; At<void*>(g_renderer, 0x2f0) = &g_clothRenderer;
    Run(1.0f, 0.0f); Run(13.0f, 0.5f); Run(-17.0f, 0.5f); Run(18.0f, 1.0f); Run(40.0f, 1.0f);
    static const float turned[9] = { 1.0f, 0.3f, -0.2f, 0.4f, 0.9f, 0.1f, -0.5f, 0.2f, 1.1f }; for (i = 0; i < 9; ++i) m[i] = turned[i]; m[10] = 6.0f; m[11] = 5.0f; Run(12.0f, 0.4167f);                       // the centre goes to (12.3, 8.7, 8.3): 14.167 away
    At<void*>(g_self, 0x10) = g_simulationArray; Function(g_self, 0, g_primitive, g_sub, 5); EXPECT("");                                                               // no simulation
    printf(g_fails ? "00b812f0_TEST FAIL\n" : "00b812f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
