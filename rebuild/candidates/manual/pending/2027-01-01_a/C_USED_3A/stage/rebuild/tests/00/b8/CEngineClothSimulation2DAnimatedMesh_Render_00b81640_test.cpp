// Behaviour test for 0x00B81640, the fade of a cloth by its distance from the camera, CEngineClothSimulationMeshBase::CalculateFadeOut in the row's object, reads NEngineInternal::GPCamera: 0 up to the start, then rising to 1. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QBEPBVC3DVector@@ABVC3DMesh2@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetBoneTransformations@CEngineInternalPrimitiveAnimatedMesh@@QAEPBVCMatrix4x4@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPositionBuffer@CEngineClothRenderer@@QAEPAVC4DVector@@K@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?PrepareForRendering@CParticleProgram@@QAEXPAVC4DVector@@AAVCParticleSimulation@@MMABVC3DAnimationBlendState@@2MAAVC3DAnimationManager@@PBVC3DVector@@PBVCMatrix4x4@@ABVC3DMesh2@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Render2DClothPrimitive@CEngineClothRenderer@@QAEXABVCParticleSimulation@@ABVC3DClothPrimitive@@ABVC3DPrimitive2@@ABVCEngineSubPrimitiveMeshBase@@AAVCEngineInternalPrimitiveMeshBase@@ABVCMatrix3x4@@W4ERenderPassType@@_N@Z=_NeverCalled")
#include <math.h>
extern "C" { char *g_camera, *g_simulation; }
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_g_camera")
#pragma comment(linker, "/alternatename:?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A=_g_simulation")
extern "C" float __fastcall FadeOut(const void* cloth, void*, const float* position);
#pragma comment(linker, "/alternatename:@FadeOut@12=?CalculateFadeOut@CEngineClothSimulationMeshBase@@IBEMABVC3DVector@@@Z")
int main()
{
    static char camera[0x60], simulation[0x1070]; g_camera = camera; g_simulation = simulation; float* eye = &At<float>(camera, 0x54); float* set = &At<float>(simulation, 0x1060); int zero = 0, one = 0, between = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        float p[3]; for (int i = 0; i < 3; ++i) { eye[i] = (float)Random(200); p[i] = (float)Random(200); } set[0] = (float)(1 + Random(3)); set[1] = (float)(1 + Random(7)) / 8.0f; set[2] = (float)(20 + Random(100));        // scale, start as a part of the end, end
        double x = p[0] - eye[0], y = p[1] - eye[1], z = p[2] - eye[2]; float far_ = (float)sqrt(x * x + y * y + z * z), start = (float)((double)set[1] * set[2] * set[0]), got = FadeOut(0, 0, p);
        double want = far_ > start ? ((double)far_ - start) / ((double)set[2] * set[0] - start) : 0.0; if (far_ > start && !(want <= 1.0)) want = 1.0;
        CHECK(fabs(got - want) < 1e-5); zero += got == 0; one += got == 1; between += got > 0 && got < 1;
    }
    CHECK(zero > 1000 && one > 1000 && between > 1000);
    printf(g_fails ? "00b81640_TEST FAIL\n" : "00b81640_TEST PASS\n");
    return g_fails ? 1 : 0;
}
