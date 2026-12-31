// Behaviour test for 0x00A5D870, run on the object of the row: CShaderResource::CShaderResource() -- the base class first, then the vertex shader input at +0x18; no shader bank, no shaders,
// no declaration, vertex format 0 and no render manager; nothing behind the 60 bytes is written; the class table stands in place before the input is built, and its slot 0 is the deleting destructor.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[256]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran %s expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static unsigned long g_raw[17]; static void* g_heap;                                   // one word before the object and one behind it
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_raw + 1); Log("base"); g_raw[1] = 0x11111111; return self; }
extern "C" void* __fastcall Input(void* self)
{
    CHECK(self == g_raw + 7); Log("input"); CHECK(g_raw[1] != 0x11111111);             // the class table is set by now
    CHECK(g_raw[2] == 0 && g_raw[3] == 0 && g_raw[4] == 0 && g_raw[5] == 0);           // the bank and the shaders too
    for (int i = 7; i < 14; ++i) g_raw[i] = 0x22220000 + i;
    return self;
}
extern "C" void __fastcall Destructor(void* self) { CHECK(self == g_raw + 1 || self == g_heap); Log("destructor"); }
extern "C" void __fastcall Unused(void*) { ++g_fails; Log("unexpected"); }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??0CVertexShaderInput@@QAE@XZ=@Input@4")
#pragma comment(linker, "/alternatename:??1CShaderResource@@UAE@XZ=@Destructor@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Unused@4")
void operator delete(void* block) { CHECK(block == g_heap); Log("delete"); free(block); }
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CShaderResource@@AAE@XZ")
typedef void* (__fastcall *DeletingDestructor)(void* self, void*, unsigned int flags);
int main()
{
    static const unsigned long fills[3] = { 0xCDCDCDCD, 0, 0xFFFFFFFF };
    for (int f = 0; f < 3; ++f) {
        for (int i = 0; i < 17; ++i) g_raw[i] = fills[f];
        CHECK(Function(g_raw + 1) == g_raw + 1); EXPECT("base input ");
        CHECK(g_raw[0] == fills[f] && g_raw[16] == fills[f]);                          // sizeof 60
        for (int o = 2; o < 7; ++o) CHECK(g_raw[o] == 0);                              // +0x04 ShaderBank, +0x08 Shaders, +0x14 ShaderRenderManager
        for (int n = 7; n < 14; ++n) CHECK(g_raw[n] == 0x22220000 + (unsigned long)n); // +0x18 VertexShaderInput, as its constructor left it
        CHECK(g_raw[14] == 0 && g_raw[15] == 0);                                       // +0x34 VertexShaderDeclaration, +0x38 VertexFormat
        DeletingDestructor slot0 = *(DeletingDestructor*)g_raw[1];
        CHECK(slot0(g_raw + 1, 0, 0) == g_raw + 1); EXPECT("destructor ");
        g_heap = malloc(60); slot0(g_heap, 0, 1); EXPECT("destructor delete ");
    }
    printf(g_fails ? "00a5d870_TEST FAIL\n" : "00a5d870_TEST PASS\n");
    return g_fails ? 1 : 0;
}
