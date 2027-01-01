// Behaviour test for 0x009D8B40, on the row's own object -- the destructor switches back to the saved states where the present ones differ, vertex shaders first; all 16 combinations.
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
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CScopedShadersEnable@@QAE@XZ")
int main()
{
    for (int k = 0; k < 16; ++k) {
        int oldVertex = k & 1, oldPixel = k >> 1 & 1, vertex = k >> 2 & 1, pixel = k >> 3; unsigned char scope[4] = { (unsigned char)oldVertex, (unsigned char)oldPixel, 0x5A, 0x5A }, before[4]; memcpy(before, scope, 4); memset(g_manager, 0x5A, sizeof g_manager); g_manager[0x390] = (unsigned char)vertex; g_manager[0x391] = (unsigned char)pixel; g_log[0] = 0;
        char want[4] = ""; if (oldVertex != vertex) strcat(want, oldVertex ? "V" : "v"); if (oldPixel != pixel) strcat(want, oldPixel ? "P" : "p");
        Function(scope); CHECK(memcmp(scope, before, 4) == 0); CHECK(strcmp(g_log, want) == 0); CHECK(g_manager[0x390] == oldVertex && g_manager[0x391] == oldPixel);
    }
    printf(g_fails ? "009d8b40_TEST FAIL\n" : "009d8b40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
