// Behaviour test for 0x009D8AD0, on the row's own object -- the constructor saves both states, then switches the ones that differ, vertex shaders first; all 16 combinations.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[64];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned char g_manager[0x1000]; unsigned char g_manager[0x1000];   // the singleton 0x013BC470; vertex shaders enabled +0x390, pixel shaders enabled +0x391
extern "C" void __fastcall VertexOn(void* m) { CHECK(m == g_manager); strcat(g_log, "V"); g_manager[0x390] = 1; }
extern "C" void __fastcall VertexOff(void* m) { CHECK(m == g_manager); strcat(g_log, "v"); g_manager[0x390] = 0; }
extern "C" void __fastcall PixelOn(void* m) { CHECK(m == g_manager); strcat(g_log, "P"); g_manager[0x391] = 1; }
extern "C" void __fastcall PixelOff(void* m) { CHECK(m == g_manager); strcat(g_log, "p"); g_manager[0x391] = 0; }
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_manager")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=@VertexOn@4")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=@VertexOff@4")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=@PixelOn@4")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=@PixelOff@4")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@AAEXXZ=@VertexOn@4")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@AAEXXZ=@VertexOff@4")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@AAEXXZ=@PixelOn@4")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@AAEXXZ=@PixelOff@4")
extern "C" void* __fastcall Function(void* self, void*, bool vertex, bool pixel);
#pragma comment(linker, "/alternatename:@Function@16=??0CScopedShadersEnable@@QAE@_N0@Z")
int main()
{
    for (int k = 0; k < 16; ++k) {
        int vertex = k & 1, pixel = k >> 1 & 1, wasVertex = k >> 2 & 1, wasPixel = k >> 3; unsigned char scope[4]; memset(scope, 0x5A, 4); memset(g_manager, 0x5A, sizeof g_manager); g_manager[0x390] = (unsigned char)wasVertex; g_manager[0x391] = (unsigned char)wasPixel; g_log[0] = 0;
        char want[4] = ""; if (vertex != wasVertex) strcat(want, vertex ? "V" : "v"); if (pixel != wasPixel) strcat(want, pixel ? "P" : "p");
        CHECK(Function(scope, 0, vertex != 0, pixel != 0) == scope); CHECK(scope[0] == wasVertex && scope[1] == wasPixel && scope[2] == 0x5A && scope[3] == 0x5A); CHECK(strcmp(g_log, want) == 0); CHECK(g_manager[0x390] == vertex && g_manager[0x391] == pixel);
    }
    printf(g_fails ? "009d8ad0_TEST FAIL\n" : "009d8ad0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
