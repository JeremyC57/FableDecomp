// Links the row's object: CEngineSurfaceCompositionManager::UpdateDiskCacheTexture(cache, level, is_bump). False when the picture made last for this pair of texture and morph is still nearly the same, or when a layer's picture is not to be had at the
// level; else a bank entry "texture-morph" is made if there is none, the layers are composed (RenderToTexture, in the same object) into a scratch texture picked by size and alpha, the morph, the level and the time are remembered and the
// texture is written to the bank. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
#include <malloc.h>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
#define RANDOM_LAYERS 4
void* __cdecl operator new(unsigned int n) { return malloc(n); } void __cdecl operator delete(void* p) { free(p); }
static char g_logs[2][16384]; static char* g_log = g_logs[0]; static int g_said = 0; static void Say(const char* form, ...) { va_list a; va_start(a, form); g_said += std::vsprintf(g_log + g_said, form, a); va_end(a); g_log[g_said++] = '\n'; g_log[g_said] = 0; }
static unsigned long g_random = 1; static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)(g_random >> 16 & 0x7FFF) % n; }
struct Text { const char* Chars; }; static int g_texts = 0; static char g_chars[64][64]; static int g_char = 0; static Text* Put(Text* t, const char* s) { ++g_texts; std::strcpy(g_chars[g_char], s); t->Chars = g_chars[g_char++]; return t; }
struct Count { long Refs; void (__fastcall* Give)(void*); void* What; }; struct Picture { long Refs; long a; void* Texture; Count* Counted; unsigned char b[10], Flags; }; struct Loading { const void* const* Table; long Refs; unsigned long a[5]; Picture* Now; unsigned long b[4]; int Busy; unsigned long c; signed char Level; unsigned char d[11]; };
struct Header { unsigned short a[3], Width, Height, b[3]; bool Alpha; }; struct Frame { unsigned long a[2]; Loading* Data; Header* Info; };
struct Blend { long Texture, Type; unsigned long Colour, Shine; }; struct Blends { Blend *first, *last, *end; }; struct Morph { long Texture, Id; Blends Layers; };
static struct { unsigned long a[8]; Morph Now; unsigned long b[5]; unsigned long Level; unsigned long c[3]; unsigned long Bank; unsigned long d; double Time; } g_cache; static struct { unsigned char Bytes[0x1100]; } g_manager;
struct Layer { bool Has, HasNow, Busy, GoesOn, Forced; int Refs, Level, After; bool Flag, Counted, Freed; }; static Layer g_layers[RANDOM_LAYERS]; static Frame g_frames[RANDOM_LAYERS]; static Loading g_load[RANDOM_LAYERS * 2]; static Header g_header; static int g_textures[8];
static unsigned char g_resources[0x4000], g_bank[0x400], g_render[0x4000]; static unsigned char g_infos[8 * 0x2C];
static int g_layer_count = 0, g_wide = 0, g_high = 0, g_level = 0, g_max = 0, g_texture = 0, g_id = 0, g_entry = 0, g_bump = 0; static bool g_node = false, g_same = false, g_keep = false; static int g_find = 0; static Count* g_kept = 0; static bool g_model = false;
static void Ready(int i) { Loading* d = g_frames[i].Data; Layer& l = g_layers[i]; if (d->Now) return; Picture* p = (Picture*)malloc(sizeof(Picture)); std::memset(p, 0, sizeof(*p)); p->Refs = l.Refs; p->Texture = &g_textures[i]; p->Flags = (unsigned char)(l.Flag ? 0xFF : 0xEF); if (l.Counted) { p->Counted = (Count*)malloc(sizeof(Count)); extern void __fastcall Given(void*); p->Counted->Refs = 1 + i % 2; p->Counted->Give = Given; p->Counted->What = &g_textures[i]; } d->Now = p; }
void __fastcall Given(void* what) { Say("given %d", (int)((int*)what - g_textures)); }
static int Of(const Loading* d) { return (int)(d - g_load) % RANDOM_LAYERS; }
extern "C" void __fastcall FrameEnd(void* self, int) { CHECK(self == g_bank); Say("frame end"); } extern "C" void __fastcall Wait(void* self, int) { CHECK(self == g_render); Say("wait"); }
extern "C" Text* __fastcall Number(Text* to, long n) { char t[16]; std::sprintf(t, "%ld", n); return Put(to, t); } extern "C" Text* __fastcall PlusChars(Text* to, const Text* a, const char* b) { char t[64]; std::sprintf(t, "%s%s", a->Chars, b); return Put(to, t); } extern "C" Text* __fastcall Plus(Text* to, const Text* a, const Text* b) { return PlusChars(to, a, b->Chars); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* s, long n) { CHECK(n == -1); return Put(self, s); } extern "C" void __fastcall TextGone(Text* self, int) { CHECK(self->Chars >= g_chars[0] && self->Chars < g_chars[64]); --g_texts; self->Chars = "gone"; }
extern "C" unsigned long __fastcall Find(void* self, int, const Text* name) { CHECK(self == g_manager.Bytes + 0x8C); Say("find %s", name->Chars); return g_find++ ? 4711 : g_entry; }
struct Node { unsigned long a[4]; long Key[2]; Morph Value; }; static Node g_head, g_one; static Morph g_made; static bool Key(const long* key) { return key[0] == g_texture && key[1] == g_id; }
extern "C" Node* __fastcall MapFind(Node** self, int, const long* key) { CHECK((void*)self == g_manager.Bytes + 0x9BC && Key(key)); Say("map find"); return g_node ? &g_one : &g_head; }
extern "C" Morph* __fastcall MapAt(Node** self, int, const long* key) { CHECK((void*)self == g_manager.Bytes + 0x9BC && Key(key)); Say("map at"); return &g_made; }
extern "C" bool __fastcall Near(void* self, int, const Morph* a, const Morph* b, float limit) { CHECK(self == &g_manager && a == &g_cache.Now && b == &g_one.Value && limit == 0.125f); Say("near"); return g_same; }
extern "C" Blends* __fastcall BlendsSet(Blends* self, int, const Blends* from) { CHECK(self == &g_made.Layers && from == &g_cache.Now.Layers); Say("blends"); return self; }
struct StateBlock { const void* Table; long All[24]; }; static StateBlock* g_state = 0; extern "C" const void* const StateTable[];
extern "C" void __fastcall Usual(StateBlock* self, int, StateBlock* to) { int i; CHECK(self == to && self->Table == StateTable && SizeOf(self) == 0x64); for (i = 0; i < 14; ++i) CHECK(self->All[i] == -1); g_state = self; Say("usual"); }
extern "C" void __fastcall Add(void* self, int, const Text* name, unsigned long size, const Text* other, StateBlock* block, Count* count) { CHECK(self == g_manager.Bytes + 0x8C && size == 0 && other->Chars[0] == 0 && block == g_state && count->What == block && count->Refs == 2); Say("add %s", name->Chars); if (g_keep) g_kept = count; else --count->Refs; }
extern "C" const Frame* __fastcall Info(void* self, int, unsigned long index) { CHECK(self == &g_manager && index >= 100 && (int)index < 100 + g_layer_count); Say("info %lu", index); return &g_frames[index - 100]; }
static bool Begin(Loading* d, int level) { Say("begin %d at %d", Of(d), level); int i = Of(d); if (g_layers[i].GoesOn) d->Busy = 1; d->Level = (signed char)g_layers[i].After; return true; }
extern "C" void __fastcall BeginLoading(Loading* self, int, unsigned long level, unsigned long how) { CHECK(how == 25); Begin(self, level); }
extern "C" Loading* __fastcall LoadingMake(Loading* self, int, const Frame* frame) { int i = (int)(frame - g_frames); CHECK(SizeOf(self) == 0x44); Say("new data %d", i); std::memset(&g_load[i + RANDOM_LAYERS], 0, sizeof(Loading)); free(self); g_load[i + RANDOM_LAYERS].Refs = 1; return &g_load[i + RANDOM_LAYERS]; }
static bool Force(int i) { Say("force %d", i); return g_layers[i].Forced; } extern "C" bool __fastcall Forced(const Frame* self, int, unsigned long how) { int i = (int)(self - g_frames); CHECK(how == 25); if (!Force(i)) return false; Ready(i); return true; }
extern "C" void __fastcall PictureEnd(Picture* self, int) { Say("picture end %d", (int)((int*)self->Texture - g_textures)); }
extern "C" void* __fastcall Start(void* self, int, long handle) { CHECK(self == g_resources + 0x3190); Say("start %ld", handle); return &g_textures[6 + (handle < 2000)]; } extern "C" void __fastcall Stop(void* self, int, long handle) { CHECK(self == g_resources + 0x3190); Say("stop %ld", handle); }
extern "C" double __cdecl Time() { Say("time"); return 1234.5; }
extern "C" void __fastcall Write(void* self, int, void* texture, void* bank, unsigned long index, bool alpha) { CHECK(self == &g_manager && texture == &g_textures[6] && bank == g_manager.Bytes + 0x8C); Say("write %lu %d", index, alpha); }
extern "C" void* __fastcall Surface(const void* self, int, unsigned long* to, long level) { Say("surface %d %ld", (int)((const int*)self - g_textures), level); to[0] = 0; return to; } extern "C" void __fastcall SurfaceEnd(void*, int) { }
extern "C" void __fastcall ShaderNone(void*, int) { } extern "C" void __fastcall ShaderOne(void*, int, long) { } extern "C" void __fastcall ShaderSet(void*, int, const void* shader, bool) { CHECK(shader == g_manager.Bytes + 0xFB8); }
extern "C" void* __fastcall ComposeMake(unsigned long* self, int, void*) { std::memset(self, 0, 0x20); return self; } extern "C" void __fastcall ComposeStart(void*, int, bool alpha) { Say("compose %d", alpha); } extern "C" void __fastcall ComposeEnd(void*, int) { }
struct Corner { float X, Y, Z; unsigned long Colour; float U, V; }; static void Compose(int layer, unsigned long colour, int wide, long type) { Say("layer %d %lx 1/%d %ld", layer, colour, wide, type); } extern "C" void __fastcall Quad(void*, int, const void* texture, const Corner* c, long type) { Compose((int)((const int*)texture - g_textures), c[2].Colour, (int)(0.25f / c[0].U + 0.5f), type); }
extern "C" void __fastcall Copy(void*, int, const long* a, const void*, const long* b, unsigned long) { CHECK(a[0] == 0 && a[1] == 0 && b == a); Say("copy %ld %ld", a[2], a[3]); } extern "C" void __fastcall Maps(void* self, int, unsigned long how, unsigned long level) { CHECK(self == &g_textures[6] && how == 5); Say("maps %ld", level); }
extern "C" void __fastcall BaseGone(void*, int) { }
extern "C" void* Resources = g_resources; extern "C" void* Renderer = g_render; extern "C" unsigned char Shaders[0x1000] = { 0 }; extern "C" void* ShadersAt = Shaders;
#pragma comment(linker, "/alternatename:?FrameEnd@CGraphicDataBank@@QAEXXZ=@FrameEnd@8")
#pragma comment(linker, "/alternatename:?WaitWhileGPUIsBusy@CRenderManagerCore@@QAEXXZ=@Wait@8")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@PlusChars@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@Plus@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:?FindIndexBySymbol@CBankFile@@QBEKABVCCharString@@@Z=@Find@12")
#pragma comment(linker, "/alternatename:?_M_find@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@JJ@2@@Z=@MapFind@12")
#pragma comment(linker, "/alternatename:??A?$map@U?$pair@JJ@std@@VCEngineTextureMorph@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAEAAVCEngineTextureMorph@@ABU?$pair@JJ@1@@Z=@MapAt@12")
#pragma comment(linker, "/alternatename:?IsNearlyIdentical@CEngineSurfaceCompositionManager@@AAE_NABVCEngineTextureMorph@@0M@Z=@Near@20")
#pragma comment(linker, "/alternatename:??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z=@BlendsSet@12")
#pragma comment(linker, "/alternatename:?GetDefault@CGraphicBankStateBlock@@UAEXAAVCBankStateBlock@@@Z=@Usual@12")
#pragma comment(linker, "/alternatename:?AddEntry@CBankFile@@QAEXABVCCharString@@K0V?$CCountedPointer@VCBankStateBlock@@@@@Z=@Add@28")
#pragma comment(linker, "/alternatename:?GetGraphicInfo@CEngineSurfaceCompositionManager@@AAEPBVCGraphicInfoFrame@@K@Z=@Info@12")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=@BeginLoading@16")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=@LoadingMake@12")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=@Forced@12")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=@PictureEnd@8")
#pragma comment(linker, "/alternatename:?StartTextureUse@CGPUScratchBufferTextureManager@@QAEPAVCTexture@@J@Z=@Start@12")
#pragma comment(linker, "/alternatename:?EndTextureUse@CGPUScratchBufferTextureManager@@QAEXJ@Z=@Stop@12")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_Time")
#pragma comment(linker, "/alternatename:?WriteTextureToBank@CEngineSurfaceCompositionManager@@AAEXAAVCTexture@@AAVCGraphicDataBank@@K_N@Z=@Write@24")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=@Surface@16")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@SurfaceEnd@8")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=@ShaderNone@8")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=@ShaderNone@8")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=@ShaderNone@8")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=@ShaderNone@8")
#pragma comment(linker, "/alternatename:?SetVertexShaderConstantLayout@CShaderRenderManager@@QAEXJ@Z=@ShaderOne@12")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=@ShaderSet@16")
#pragma comment(linker, "/alternatename:??0CSurfaceCompositor@@QAE@AAVCSurface@@@Z=@ComposeMake@12")
#pragma comment(linker, "/alternatename:?StartComposition@CSurfaceCompositor@@QAEX_N@Z=@ComposeStart@12")
#pragma comment(linker, "/alternatename:?EndComposition@CSurfaceCompositor@@QAEXXZ=@ComposeEnd@8")
#pragma comment(linker, "/alternatename:?CompositeQuad@CSurfaceCompositor@@QAEXABVCTexture@@QBVCVertexType@1@W4ECompositeBlendType@@@Z=@Quad@20")
#pragma comment(linker, "/alternatename:?CopyFromSurface@CSurface@@QAEXPBVC2DBoxI@@ABV1@0K@Z=@Copy@24")
#pragma comment(linker, "/alternatename:?GenerateMipmaps@CTexture@@QAEXKK@Z=@Maps@16")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Resources")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Renderer")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_Shaders")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_ShadersAt")
#pragma comment(linker, "/alternatename:_StateTable=??_7CGraphicBankStateBlock@@6B@")
extern "C" bool __fastcall Row(void* self, int, void* cache, unsigned long level, bool is_bump);
#pragma comment(linker, "/alternatename:@Row@20=?UpdateDiskCacheTexture@CEngineSurfaceCompositionManager@@AAE_NAAVCCompositeSurfaceCache@@K_N@Z")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Never")
#pragma comment(linker, "/alternatename:?Set@CGraphicBankStateBlock@@MAEXPBVCBankStateBlock@@@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateCRC@CGraphicBankStateBlock@@UAEKXZ=_Never")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateCameraPos@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceLighting@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z=_Never")
#pragma comment(linker, "/alternatename:?UpdateLightGlobals@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateFogColour@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateAmbient@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateBoneTransform@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdatePixelShader@CShaderRenderManager@@AAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetVSConstants@CShaderRenderManager@@AAEXJPBXK@Z=_Never")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_nothing")
static void Other() { CHECK(!"another slot"); } static long __stdcall DataGone() { return 0; } static const void* const g_load_table[4] = { (void*)Other, (void*)DataGone, (void*)Other, (void*)Other };
static int TopBit(long v) { int n = -1; while (v) { v >>= 1; ++n; } return n; }
static void Set(unsigned long seed)                                                            // the state before the call, the same for the row and the test
{
    int i, k; g_random = seed * 977; NewHeap(); g_texts = g_char = g_find = g_said = 0; g_kept = 0; g_state = 0; g_layer_count = Any(RANDOM_LAYERS + 1); g_wide = 32 << Any(5); g_high = 32 << Any(5); g_wide += Any(2) * (g_wide / 4); if (g_wide > 32 && Any(3) == 0) --g_wide; if (g_high > 32 && Any(3) == 0) --g_high; g_max = 64 << Any(3); g_level = Any(2); { long w = g_wide >> g_level, h = g_high >> g_level; while (w > g_max || h > g_max) { w /= 2; h /= 2; } if (w < 32 || h < 32) { g_level = 0; g_high = g_wide = 512; } } g_header.Width = (unsigned short)g_wide; g_header.Height = (unsigned short)g_high; g_header.Alpha = Any(2) != 0; g_texture = Any(8); g_id = 30 + Any(9); g_entry = Any(2) * 55; g_bump = Any(2); g_node = Any(2) != 0; g_same = Any(3) == 0; g_keep = Any(2) != 0;
    std::memset(&g_manager, 0x5A, sizeof(g_manager)); std::memset(&g_cache, 0x5A, sizeof(g_cache)); static Frame original; original.Info = &g_header; original.Data = 0; for (i = 0; i < 8; ++i) *(void**)(g_infos + i * 0x2C + 0x28) = i == g_texture ? (void*)&original : 0; *(void**)(g_resources + 0x954) = g_bank; *(void**)(g_bank + 0x1E0) = g_infos; *(void**)(g_bank + 0x1E4) = g_infos + sizeof(g_infos); std::memset(g_render, 0, sizeof(g_render)); std::memset(Shaders, 0, sizeof(Shaders)); Shaders[0x1E8] = 1;
    static Blend blends[RANDOM_LAYERS + 2]; g_cache.Now.Texture = g_texture; g_cache.Now.Id = g_id; g_cache.Now.Layers.first = blends; g_cache.Now.Layers.last = blends + g_layer_count; g_cache.Now.Layers.end = blends + RANDOM_LAYERS + 2; *(Node**)(g_manager.Bytes + 0x9BC) = &g_head; *(float*)(g_manager.Bytes + 0x9C8) = 0.125f; *(long*)(g_manager.Bytes + 0x10C8) = g_max;
    for (i = 0; i < 2; ++i) for (k = 0; k < 16; ++k) { ((long*)(g_manager.Bytes + 0xFC0 + 0x80 * i))[2 * k] = 1000 + 100 * i + k; ((long*)(g_manager.Bytes + 0xFC0 + 0x80 * i))[2 * k + 1] = 2000 + 100 * i + k; } std::memset(&g_made, 0, sizeof(g_made));
    for (i = 0; i < g_layer_count; ++i) {
        Layer& l = g_layers[i]; l.Has = Any(4) != 0; l.HasNow = Any(4) != 0; l.Busy = Any(6) == 0; l.GoesOn = Any(3) == 0; l.Forced = Any(9) != 0; l.Refs = Any(3) != 0; l.Level = Any(4); l.After = Any(12) ? 0 : 3; l.Flag = Any(2) != 0; l.Counted = Any(2) != 0; blends[i].Texture = 100 + i; blends[i].Type = 1 + Any(4); blends[i].Colour = 0xFF000000 + Any(30000); blends[i].Shine = 7; g_frames[i].Info = 0; g_frames[i].Data = l.Has ? &g_load[i] : 0;
        std::memset(&g_load[i], 0, sizeof(Loading)); g_load[i].Table = g_load_table; g_load[i].Refs = 1; g_load[i].Level = (signed char)l.Level; g_load[i].Busy = 0; if (l.Has && l.HasNow) Ready(i);
    }
    long wide = g_wide >> g_level, high = g_high >> g_level; while (wide > g_max || high > g_max) { wide /= 2; high /= 2; } *(unsigned long*)(g_manager.Bytes + 0x10CC) = (wide < high ? wide : high) / 2 + 1;
}
static void Let(Picture* p) { if (--p->Refs) return; if (p->Flags & 16) PictureEnd(p, 0); if (p->Counted) if (--p->Counted->Refs == 0) { Given(p->Counted->What); free(p->Counted); } p->Texture = 0; p->Counted = 0; free(p); }
static bool Told()
{
    char name[64]; int i, level = g_level, taken = 0; bool good = true; Picture* mine[RANDOM_LAYERS]; Say("frame end"); Say("wait"); std::sprintf(name, "%d-%d", g_texture, g_id); Say("find %s", name); g_cache.Bank = g_entry; Say("map find"); if (g_node) { Say("near"); if (g_same) return false; }
    if (!g_entry) { Say("usual"); Say("add %s", name); Say("find %s", name); g_cache.Bank = 4711; }
    long wide = g_wide >> level, high = g_high >> level; while (wide > g_max || high > g_max) { wide /= 2; high /= 2; ++level; } bool alpha = g_header.Alpha && !g_bump; int which = (alpha ? 100 : 0) + (TopBit(wide) - 5) * 4 + TopBit(high) - 5; Say("start %d", 2000 + which);
    for (i = 0; i < g_layer_count && good; ++i) {
        Frame& f = g_frames[i]; Say("info %d", 100 + i); bool now = false; if (f.Data && f.Data->Now) { now = true; if (level < f.Data->Level) { Begin(f.Data, level); now = f.Data->Busy == 0; } }
        if (!now) { if (!f.Data) { Say("new data %d", i); std::memset(&g_load[i + RANDOM_LAYERS], 0, sizeof(Loading)); f.Data = &g_load[i + RANDOM_LAYERS]; f.Data->Refs = 1; } Begin(f.Data, level); if (!Force(i)) { good = false; break; } Ready(i); }
        mine[taken] = f.Data->Now; ++mine[taken++]->Refs; if (f.Data->Level > level) good = false;
    }
    if (good) {
        Say("start %d", 1000 + which); Say("surface 7 0"); Say("surface 6 0"); Say("compose %d", alpha); for (i = 0; i < g_layer_count; ++i) Compose(i, g_cache.Now.Layers.first[i].Colour, wide, g_cache.Now.Layers.first[i].Type); Say("copy %ld %ld", wide, high); Say("maps 0"); Say("stop %d", 1000 + which);
        Say("map at"); g_made.Texture = g_texture; g_made.Id = g_id; Say("blends"); g_cache.Level = level; Say("time"); g_cache.Time = 1234.5; Say("wait"); Say("write %lu %d", g_cache.Bank, alpha); Say("stop %d", 2000 + which);
    }
    for (i = 0; i < taken; ++i) Let(mine[i]); return good;
}
int main()
{
    unsigned long seed; int good = 0; static unsigned char cache[sizeof(g_cache)], made[sizeof(g_made)], manager[sizeof(g_manager)]; for (seed = 1; seed <= 4000 && g_bad == 0; ++seed) {
        g_log = g_logs[0]; Set(seed); std::memcpy(manager, &g_manager, sizeof(manager)); char* stack = (char*)_alloca(16); bool a = Row(&g_manager, 0, &g_cache, g_level, g_bump != 0); CHECK(stack - (char*)_alloca(16) == 16); if (g_kept) { CHECK(g_kept->Refs == 1); free(g_kept->What); free(g_kept); } int live = Live(); CHECK(g_texts == 0 && g_wrong == 0 && std::memcmp(manager, &g_manager, sizeof(manager)) == 0); std::memcpy(cache, &g_cache, sizeof(cache)); std::memcpy(made, &g_made, sizeof(made));
        g_log = g_logs[1]; Set(seed); bool b = Told(); good += b; CHECK(a == b && live == Live() && std::memcmp(cache, &g_cache, sizeof(cache)) == 0 && std::memcmp(made, &g_made, sizeof(made)) == 0); if (std::strcmp(g_logs[0], g_logs[1]) != 0) { std::printf("seed %lu\n%s---\n%s", seed, g_logs[0], g_logs[1]); ++g_bad; }
    }
    CHECK(good > 500); if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b2d330_TEST PASS\n");
    return 0;
}
