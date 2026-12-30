// Links the row's object: CEngineScreenEffectOutlineGlow::CEngineScreenEffectOutlineGlow(init). One page and three textures (256 and twice 128 wide) of the scratch buffer, three squares of four corners with their texture places, three pairs of
// shaders by name (flag 0x40 of the start values: the simple pixel shaders), the start values of the effect; the shader a member had before and every shader handed out on the way lose one user. The other units' functions are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Shader { void* const* Table; unsigned long A; long PixelRefs; unsigned long B; long VertexRefs; int Index; int Gone; }; struct Holder { const void* Table; Shader* At; };
enum { WORDS = 0x1E4 / 4 + 8 }; union Word { unsigned long L; float F; }; static Word g_mem[WORDS], g_want[WORDS]; static Word* const g_self = g_mem + 4;
static unsigned long g_manager[0x3200 / 4]; extern "C" unsigned long* Manager; unsigned long* Manager = g_manager; static int g_pages = 0, g_textures = 0, g_strings = 0, g_made = 0, g_asked = 0, g_bases = 0, g_components = 0, g_formats = 0, g_old = 0; static char g_vertex, g_pixel; static bool g_simple = false;
static void* __fastcall ShaderGone(Shader* self, int, unsigned int flags) { CHECK(flags == 1 && (self->Index < 6 ? self->VertexRefs == 0 || self->PixelRefs == 0 : 1)); ++self->Gone; return self; } static void* const g_shader_table[1] = { (void*)ShaderGone };
static Shader g_given[6], g_before[6];                                                   // the six shaders handed out and the six that the members had
extern "C" void* const OwnTable[]; extern "C" void* const TargetTable[]; extern "C" void* const SurfaceTable[];
extern "C" void* __fastcall ComponentMake(void* self, int) { ++g_components; CHECK(self == g_self); return self; }
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; CHECK(self == g_self + 0x14C / 4); return self; }
static void Make(Holder* self, int kind) { int k = (int)((Word*)self - g_self) * 4; CHECK(k == 0x180 + 0x10 * (g_made / 2) + 8 * kind && g_made % 2 == kind); self->Table = (void*)0x31; self->At = g_old ? &g_before[g_made] : 0; ++g_made; }
extern "C" void* __fastcall VertexMake(Holder* self, int) { Make(self, 0); return self; }
extern "C" void* __fastcall PixelMake(Holder* self, int) { Make(self, 1); return self; }
extern "C" void __fastcall FormatMake(unsigned long* self, int, unsigned long format) { ++g_formats; CHECK(format == 21 && *self == 0xFFFFFFFF); *self = 0x4444; }
extern "C" long __fastcall Page(void* self, int, long kind, int flag) { ++g_pages; CHECK(self == g_manager + 0x3190 / 4 && kind == 0 && (flag & 255) == 1); return 0x900; }
extern "C" long __fastcall Texture(void* self, int, long page, const long* size, long levels, const unsigned long* format, unsigned long usage, int flag) { long n = g_textures++ ? 128 : 256; CHECK(self == g_manager + 0x3190 / 4 && page == 0x900 && size[0] == n && size[1] == n && levels == 1 && *format == 0x4444 && usage == 1 && (flag & 255) == 0); return 0x910 + g_textures; }
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { --g_strings; *self = "gone"; }
static Holder* Get(int kind, Holder* result, const char* name) { static const char* const names[6] = { "VSHADER_SCREEN_FX_GLOW_BLUR", "VSHADER_SCREEN_FX_GLOW_BLUR", "PSHADER_TEXTURE_COPY_OUTLINE", "PSHADER_TEXTURE_COPY_OUTLINE", "VSHADER_SCREEN_FX_COPY", "PSHADER_TEXTURE_APPLY_OUTLINE" }; static const int kinds[6] = { 0, 0, 1, 1, 0, 1 };
    CHECK(g_asked < 6 && kind == kinds[g_asked] && std::strcmp(name, g_simple && (g_asked == 2 || g_asked == 3) ? "PSHADER_TEXTURE_COPY_OUTLINE_SIMPLE" : names[g_asked]) == 0); result->Table = (void*)0x32; result->At = &g_given[g_asked++]; return result; }
extern "C" Holder* __fastcall GetVertex(void* self, int, Holder* result, const char* const* name) { CHECK(self == &g_vertex); return Get(0, result, *name); }
extern "C" Holder* __fastcall GetPixel(void* self, int, Holder* result, const char* const* name) { CHECK(self == &g_pixel); return Get(1, result, *name); }
extern "C" void* __fastcall Row(void* self, int, const void* init);
#pragma comment(linker, "/alternatename:@Row@12=??0CEngineScreenEffectOutlineGlow@@QAE@ABVCEngineInit@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CEngineScreenEffectOutlineGlow@@6B@")
#pragma comment(linker, "/alternatename:_TargetTable=??_7CRenderTarget@@6B@")
#pragma comment(linker, "/alternatename:_SurfaceTable=??_7CSurface@@6B@")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Manager")
#pragma comment(linker, "/alternatename:??0CEngineComponent@@QAE@XZ=@ComponentMake@8")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??0CVertexShader@@QAE@XZ=@VertexMake@8")
#pragma comment(linker, "/alternatename:??0CPixelShader@@QAE@XZ=@PixelMake@8")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=@FormatMake@12")
#pragma comment(linker, "/alternatename:?AllocteMemoryPage@CGPUScratchBufferTextureManager@@QAEJJ_N@Z=@Page@16")
#pragma comment(linker, "/alternatename:?AllocateTexture@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@JABVCPixelFormat@@K_N@Z=@Texture@32")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?GetVertexShader@CShaderResource@@QBE?AVCVertexShader@@ABVCCharString@@@Z=@GetVertex@16")
#pragma comment(linker, "/alternatename:?GetPixelShader@CShaderResource@@QBE?AVCPixelShader@@ABVCCharString@@@Z=@GetPixel@16")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCRenderTarget@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCShaderBase@@MAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?CountReferences@CVertexShader@@EAEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCVertexShader@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?CountReferences@CPixelShader@@EAEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCPixelShader@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineScreenEffectOutlineGlow@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineScreenEffectOutlineGlow@@UAE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Render@CEngineScreenEffectOutlineGlow@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCEngineScreenEffectOutlineGlow@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CEngineScreenEffectOutlineGlow@@UAE@XZ=_Never")
static void L(int offset, unsigned long value) { g_want[4 + offset / 4].L = value; } static void F(int offset, float value) { g_want[4 + offset / 4].F = value; }
static void Square(int o, float low, float high) { static const float x[4] = { -1, 1, 1, -1 }, y[4] = { -1, -1, 1, 1 }; int i; for (i = 0; i < 4; ++i) { F(o + 24 * i, x[i]); F(o + 24 * i + 4, y[i]); L(o + 24 * i + 8, 0); L(o + 24 * i + 12, 0xFFFFFFFF); F(o + 24 * i + 16, x[i] < 0 ? low : high); F(o + 24 * i + 20, y[i] < 0 ? high : low); } }
int main()
{
    int users, flags, i; static unsigned long init[0x80 / 4]; static const int members[6] = { 0x184, 0x194, 0x18C, 0x19C, 0x1A4, 0x1AC }; static const int kinds[6] = { 0, 0, 1, 1, 0, 1 }, beside[6] = { 0, 2, 1, 3, 4, 5 };
    for (users = 0; users < 3; ++users) for (g_old = 0; g_old < 3; ++g_old) for (flags = 0; flags < 256; flags += 0x20) {      // users: how many other users a shader that is handed out has; old: members with no shader, with the last user, with one of two
        std::memset(g_mem, 0x5A, sizeof(g_mem)); std::memset(g_want, 0x5A, sizeof(g_want)); std::memset(g_manager, 0x11, sizeof(g_manager)); g_manager[0x2A28 / 4] = (unsigned long)&g_vertex; g_manager[0x2A98 / 4] = (unsigned long)&g_pixel; std::memset(init, 0xFF, sizeof(init)); init[0x60 / 4] = flags | 0xFFFFFF00; g_simple = (flags & 0x40) != 0;
        g_pages = g_textures = g_strings = g_made = g_asked = g_bases = g_components = g_formats = 0; for (i = 0; i < 6; ++i) { Shader a = { g_shader_table, 1, 1 + users, 2, 1 + users, i, 0 }; g_given[i] = a; Shader b = { g_shader_table, 1, g_old, 2, g_old, 6 + i, 0 }; g_before[i] = b; }
        CHECK(Row(g_self, 0, init) == g_self); CHECK(g_pages == 1 && g_textures == 3 && g_strings == 0 && g_made == 6 && g_asked == 6 && g_bases == 1 && g_components == 1 && g_formats == 1);
        L(0, (unsigned long)OwnTable); L(0xC, 0); L(0x10, 0); L(0x14, 0); L(0x18, 0x911); L(0x1C, 0x912); L(0x20, 0x913); L(0x24, 0x900); Square(0x2C, 0.001953125f, 1.001953125f); Square(0x8C, 0.00390625f, 1.00390625f); Square(0xEC, 0, 1);
        L(0x14C, (unsigned long)TargetTable); L(0x150, (unsigned long)SurfaceTable); L(0x154, 0); L(0x158, 0); L(0x160, (unsigned long)SurfaceTable); L(0x164, 0); L(0x168, 0); for (i = 0; i < 6; ++i) { L(members[i] - 4, 0x31); L(members[i], (unsigned long)&g_given[i]); }
        F(0x1B8, 4); L(0x1BC, 0x3EAA7EFA); L(0x1C0, 0x5A5A5A00); L(0x1C4, 0); L(0x1C8, 0); L(0x1CC, 0xFFFFFFFF); L(0x1D0, 0x80); L(0x1D4, 0); L(0x1D8, 1); F(0x1DC, -0.002f); L(0x1E0, 0x5A5A0000);
        for (i = 0; i < WORDS; ++i) if (g_mem[i].L != g_want[i].L) { ++g_bad; std::printf("offset %x: %lx, wanted %lx\n", 4 * (i - 4), g_mem[i].L, g_want[i].L); }
        for (i = 0; i < 6; ++i) { Shader &a = g_given[i], &b = g_before[beside[i]]; CHECK((kinds[i] ? a.PixelRefs : a.VertexRefs) == 1 + users && (kinds[i] ? a.VertexRefs : a.PixelRefs) == 1 + users && a.Gone == 0); if (g_old) CHECK((kinds[i] ? b.PixelRefs : b.VertexRefs) == g_old - 1 && b.Gone == (g_old == 1)); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b891b0_TEST PASS\n");
    return 0;
}
