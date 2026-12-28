// Behaviour test for 0x00B2FC50: CEngineCamera::RefreshD3DTransforms() -- gives both render managers the transforms of the camera
// Every call in its order with what it gets: the window as a box, view, perspective, projection, the position, and the identity as world transform.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Function(void* camera);
#pragma comment(linker, "/alternatename:@Function@4=?RefreshD3DTransforms@CEngineCamera@@QAEXXZ")
static float g_camera[0x1C0 / 4]; static char g_core[4], g_shader[4]; extern "C" { void* g_renderManager; void* g_shaderManager; } static const float* g_box;
extern "C" void __fastcall ToBox(const float* window, float* box) { Log("box"); CHECK(window == g_camera + 5); for (int i = 0; i < 4; ++i) box[i] = window[i] * 2; g_box = box; }
extern "C" void __fastcall SetVWindow(void* manager, void*, const float* box) { Log("window"); CHECK(manager == g_core && box == g_box && box[0] == 10 && box[1] == 12 && box[2] == 14 && box[3] == 16); }
extern "C" void __fastcall SetView(void* manager, void*, const float* view) { Log("view"); CHECK(manager == g_core && view == g_camera + 32); }
extern "C" void __fastcall SetPerspective(void* manager, void*, float nearPlane, float farPlane, float start, float end) { Log("perspective"); CHECK(manager == g_core && nearPlane == 27 && farPlane == 28 && start == 29 && end == 30); }
extern "C" void __fastcall ShaderView(void* manager, void*, const float* view) { Log("shaderview"); CHECK(manager == g_shader && view == g_camera + 32); }
extern "C" void __fastcall ShaderProjection(void* manager, void*, const float* projection) { Log("projection"); CHECK(manager == g_shader && projection == g_camera + 93); }
extern "C" void __fastcall ShaderPosition(void* manager, void*, const float* position) { Log("position"); CHECK(manager == g_shader && position == g_camera + 21); }
static bool Identity(const float* m) { for (int i = 0; i < 12; ++i) if (m[i] != (i % 4 == 0 && i < 9 ? 1.0f : 0.0f)) return false; return true; }
extern "C" void __fastcall SetWorld(void* manager, void*, const float* world) { Log("world"); CHECK(manager == g_core && Identity(world)); }
extern "C" void __fastcall ShaderWorld(void* manager, void*, const float* world) { Log("shaderworld"); CHECK(manager == g_shader && Identity(world)); }
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_renderManager")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shaderManager")
#pragma comment(linker, "/alternatename:?GFABoxToVBox@@YIXABVC2DBoxF@@AAV1@@Z=@ToBox@8")
#pragma comment(linker, "/alternatename:?SetVWindow@CRenderManagerCore@@QAEXABVC2DBoxF@@@Z=@SetVWindow@12")
#pragma comment(linker, "/alternatename:?SetViewTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z=@SetView@12")
#pragma comment(linker, "/alternatename:?SetPerspectiveTransform@CRenderManagerCore@@QAEXMMMM@Z=@SetPerspective@24")
#pragma comment(linker, "/alternatename:?SetViewTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z=@ShaderView@12")
#pragma comment(linker, "/alternatename:?SetProjectionTransform@CShaderRenderManager@@QAEXABVCMatrix4x4@@@Z=@ShaderProjection@12")
#pragma comment(linker, "/alternatename:?SetCameraPos@CShaderRenderManager@@QAEXABVC3DVector@@@Z=@ShaderPosition@12")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z=@SetWorld@12")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z=@ShaderWorld@12")
int main()
{
    g_renderManager = g_core; g_shaderManager = g_shader; float was[sizeof g_camera / 4]; for (int i = 0; i < (int)(sizeof g_camera / 4); ++i) was[i] = g_camera[i] = (float)i;
    Function(g_camera); EXPECT("box window view perspective shaderview projection position world shaderworld "); CHECK(!memcmp(was, g_camera, sizeof was));
    printf(g_fails ? "00b2fc50_TEST FAIL\n" : "00b2fc50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
