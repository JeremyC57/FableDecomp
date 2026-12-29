// Behaviour test for 0x009A25D0: CStreamingFontBank::Render -- lays out a string from the glyph cache and draws it as quads
// Every mix of the flags right, centre and middle, with and without a second texture and shaders: the corners, colours and texture places of all vertices, the calls, the index table, the states.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31                    // the constructors of the two cache tables, to create them here
#include "009a25d0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }

static char g_bank[0x3100], g_system[0x200], g_fonts[0x100], g_display[0x100], g_render[0x4000], g_text[4]; static void* g_slots[6]; static const unsigned short* g_string;
static int g_updates, g_formats, g_format, g_sets; static bool g_loaded; static float g_blockHeight;
extern "C" { char g_shaders[0x400]; unsigned long g_ops[32], g_args[16]; }
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_shaders")
#pragma comment(linker, "/alternatename:?D3DTextureOperationModeTable@CRenderStateManager@@0PAKA=_g_ops")
#pragma comment(linker, "/alternatename:?D3DTextureArgumentModeTable@CRenderStateManager@@0PAKA=_g_args")
bool g_FontQuadIndicesDirty; unsigned short g_FontQuadIndices[64 * 6];
void CTexture::Uninitialise() { }
namespace {
bool GFontTextureCacheUpdateFlag; CTexture GFontTextureCache; CStreamingGlyphAdjustment* glyphTextureCacheGlyphAdjustment;
StreamingFontCacheBufferData_static<32, 32> g_StreamingFontCacheBufferData(0, 0); StreamingFontCacheBufferData_static<64, 64> g_StreamingFontCacheBufferData2(0, 0);
void __fastcall GFUpdateFontTextureCache() { ++g_updates; }
}
C2DVector CStreamingFontBank::AlphaMaskUVMul(0.25f, 0.5f), CStreamingFontBank::AlphaMaskUVAdd(3.0f, 5.0f);
CSystemManager* __fastcall GFGetSystemManager() { return (CSystemManager*)g_system; }
const unsigned short* CWideString::GetAsCharArray() const { CHECK((const void*)this == g_text); return g_string; }
CWideString::operator const unsigned short*() const { CHECK((const void*)this == g_text); return g_string; }
const C2DExtentsI CDisplayManager::GetRenderTargetDimensions() { CHECK((void*)this == g_display); return C2DExtentsI(640, 480); }
void CRenderManagerCore::SetVertexFormat(unsigned long format) { CHECK((void*)this == g_render); g_format = format; ++g_formats; }

// glyphs: a small, b big with negative places, space; every other sign is missing
static CStreamingGlyphLookup g_glyphs[3]; static CStreamingGlyphAdjustment g_adjust[3];
static CStreamingGlyphLookup* Find(unsigned short c) { return c == 'a' ? &g_glyphs[0] : c == 'b' ? &g_glyphs[1] : c == ' ' ? &g_glyphs[2] : 0; }
CStreamingGlyphLookup* CStreamingFontBank::GlyphLookup(unsigned short c) const { CHECK((const void*)this == g_bank); return Find(c); }
static void Glyph(int i, int cell, int x, int y, int w, int h, int advance, bool big, int adjust, int scale, int baseline)
{
    CStreamingGlyphLookup& g = g_glyphs[i]; memset(&g, 0, sizeof g); g.cachePos = cell; g.indices.AdjustmentIndex = adjust; g.data.OffsetX = x; g.data.OffsetY = y; g.data.Width = w; g.data.Height = h; g.data.Advance = advance; g.data.BigChar = big;
    g_adjust[adjust].Scale = scale; g_adjust[adjust].Baseline = baseline;
}
static float Line(const unsigned short* p) { float x = 0; for (; *p && *p != '\n'; ++p) x += *p == 'a' ? 9.0f : 14.0f; return x; }
static C2DExtentsF* __fastcall Extents(void* self, void*, C2DExtentsF* result, const unsigned short* text, bool line) { CHECK(self == g_bank); if (line) { result->X = Line(text); result->Y = -1000.0f; } else { CHECK(text == g_string); result->X = -1000.0f; result->Y = g_blockHeight; } return result; }
static bool __fastcall Load(void* self, void*, const void* text, bool wait) { CHECK(self == g_bank && text == g_text && wait == (g_fonts[0x38] != 0)); return g_loaded; }

struct Vertex { float V[9]; unsigned long Colour; }; static Vertex g_want[1200], g_got[1200]; static int g_wanted, g_drawn, g_calls;
void CRenderManagerCore::DrawAsIndexedTris(const void* vertices, long stride, long count, void* indices, long triangles)
{
    CHECK((void*)this == g_render && indices == g_FontQuadIndices && triangles == count / 2 && count > 0 && count <= 256 && (count == 256 || g_drawn + count == g_wanted)); ++g_calls;
    for (int i = 0; i < count; ++i, ++g_drawn) { const float* f = (const float*)((const char*)vertices + i * stride); Vertex& v = g_got[g_drawn]; memset(&v, 0, sizeof v); memcpy(v.V, f, 16); v.Colour = *(const unsigned long*)(f + 4); memcpy(v.V + 4, f + 5, stride - 20); }
}
static void* g_device; static long g_attached[2]; static void __stdcall SetTexture(void* device, long stage, void* texture) { CHECK(device == &g_device && (stage == 0 || stage == 1)); g_attached[stage] = (long)texture; ++g_sets; }

static double Step(double w) { return (double)(int)(w < 0 ? w - 0.5 : w + 0.5); }
static void Want(double px, double py, double z, double scale, int flags, unsigned long colour, bool two)
{
    double x = px, y = flags & 8 ? floor(py - g_blockHeight * 0.5) : py; bool start = true; g_wanted = 0;
    for (const unsigned short* p = g_string; *p; ++p) {
        if (start && flags & 6) { double w = Line(p); x = flags & 4 ? floor(px - w * 0.5) : floor(px - w); } start = false;
        if (*p == '\n') { x = px; y += 21; start = true; continue; }
        const CStreamingGlyphLookup* g = Find(*p == 0xA0 ? ' ' : *p); if (!g) continue; const CStreamingGlyphAdjustment& a = g_adjust[g->indices.AdjustmentIndex]; double s = a.Scale * 0.01;
        if (g == &g_glyphs[2]) { x += Step(g->data.Advance * s); continue; }
        int columns = g->data.BigChar ? 16 : 32, rows = g->data.BigChar ? 8 : 16; double u = (double)(g->cachePos % columns) / columns, v = (double)(g->cachePos / columns) / rows, k = scale * s;
        double x0 = (x - px) * scale + g->data.OffsetX * k + px - 0.5, y0 = (y - py) * scale + (a.Baseline + g->data.OffsetY) * k + py - 0.5, x1 = x0 + g->data.Width * k, y1 = y0 + g->data.Height * k, u1 = u + g->data.Width / 1024.0, v1 = v + g->data.Height / 512.0; x += Step(g->data.Advance * s);
        for (int c = 0; c < 4; ++c) {
            bool right = c >= 2, low = c == 0 || c == 3; Vertex& t = g_want[g_wanted++]; memset(&t, 0, sizeof t); double X = right ? x1 : x0, Y = low ? y1 : y0;
            t.V[0] = (float)X; t.V[1] = (float)Y; t.V[2] = (float)z; t.V[3] = 1; t.Colour = colour; t.V[4] = (float)(right ? u1 : u); t.V[5] = (float)(low ? v1 : v); if (two) { t.V[6] = (float)((X / 320 - 1) * 0.25 + 3); t.V[7] = (float)((1 - Y / 240) * 0.5 + 5); }
        }
    }
}
static unsigned long State(int offset) { return At<unsigned long>(g_render, offset + 4); }
int main()
{
    static const unsigned short text1[] = { 'a', ' ', 'b', 0xA0, 'a', 'z', '\n', 'b', 'b', '\n', '\n', 'a', 0 }, text2[] = { 0 }; static unsigned short text3[140]; int i, k; for (i = 0; i < 139; ++i) text3[i] = i % 50 == 49 ? '\n' : i % 3 ? 'a' : 'b';
    static unsigned short text4[65]; for (i = 0; i < 64; ++i) text4[i] = 'a'; const unsigned short* texts[] = { text1, text2, text3, text4 }; static void* device[128]; device[65] = (void*)SetTexture; g_device = device;
    g_slots[1] = (void*)Extents; g_slots[4] = (void*)Load; At<void*>(g_bank, 0) = g_slots; At<unsigned long>(g_bank, 4) = 21; At<void*>(g_system, 0x84) = g_fonts; At<void*>(g_system, 0x60) = g_display; At<void*>(g_display, 8) = g_render;
    glyphTextureCacheGlyphAdjustment = g_adjust; Glyph(0, 37, 1, 3, 8, 10, 9, false, 0, 100, 2); Glyph(1, 37, -2, -4, 12, 20, 17, true, 1, 80, -3); Glyph(2, 0, 0, 0, 0, 0, 5, false, 2, 90, 0); for (i = 0; i < 32; ++i) { g_ops[i] = 100 + i; g_args[i & 15] = 200 + (i & 15); }
    static CTexture font, mask; At<long>(&GFontTextureCache, 0) = 0x1111; At<long>(&mask, 0) = 0x2222; CRGBColour colour; colour.IntValue = 0x80402010; C3DVector pos(100.25f, 50.5f, 0.75f); g_loaded = true; g_blockHeight = 41;
    for (k = 0; k < 4 * 8 * 8; ++k) {
        g_string = texts[k & 3]; int flags = (k >> 2 & 7) * 2; bool masked = (k & 32) != 0, vertexShaders = (k & 64) != 0, pixelShaders = (k & 128) != 0, two = masked && !vertexShaders; float scale = k & 4 ? 1.0f : 1.5f;
        g_shaders[0x390] = vertexShaders; g_shaders[0x391] = pixelShaders; g_fonts[0x38] = (k & 8) != 0; GFontTextureCacheUpdateFlag = (k & 16) != 0; memset(g_render, 0, sizeof g_render); At<void*>(g_render, 0x3CF0) = &g_device; At<long>(g_render, 0x2814) = 1; At<long>(g_render, 0x3D04) = 0x3333; g_attached[0] = g_attached[1] = -1;
        g_FontQuadIndicesDirty = k % 5 == 0; memset(g_FontQuadIndices, 0x5A, sizeof g_FontQuadIndices); g_updates = g_formats = g_format = g_calls = g_drawn = g_sets = 0; Want(pos.X, pos.Y, pos.Z, scale, flags, colour.IntValue, two);
        ((CStreamingFontBank*)g_bank)->CStreamingFontBank::Render(*(CWideString*)g_text, pos, scale, colour, flags, masked ? &mask : 0);
        CHECK(g_drawn == g_wanted && g_calls == (g_wanted + 255) / 256 && g_updates == (k >> 4 & 1) && g_formats == !vertexShaders && (vertexShaders || g_format == (two ? 0x244 : 0x144)) && !g_FontQuadIndicesDirty);
        for (i = 0; i < g_wanted && i < g_drawn; ++i) { bool same = g_want[i].Colour == g_got[i].Colour; for (int j = 0; j < 9; ++j) same = same && fabs(g_want[i].V[j] - g_got[i].V[j]) < 0.002; if (!same) { CHECK(!"vertex"); break; } }
        static const int corner[] = { 0, 1, 2, 2, 3, 0 }; for (i = 0; i < 64 * 6; ++i) if (g_FontQuadIndices[i] != (k % 5 ? 0x5A5A : i / 6 * 4 + corner[i % 6])) { CHECK(!"index"); break; }
        CHECK(g_attached[0] == 0 && g_attached[1] == 0 && g_sets == (masked ? 4 : 3) && At<long>(g_render, 0x3D00) == 0 && At<long>(g_render, 0x3D04) == 0 && At<long>(g_render, 0x3CB8) == 2);
        if (masked && !pixelShaders) CHECK(State(0x3218) == 101 && State(0x3358) == 200 && State(0x32B8) == 103 && State(0x3498) == 202 && State(0x3538) == 200 && State(0x322C) == 100 && State(0x32CC) == 100 && At<long>(g_render, 0x280C) == 7); else CHECK(At<long>(g_render, 0x280C) == 0 && State(0x3218) == 0);
    }
    g_loaded = false; g_calls = g_sets = g_formats = 0; ((CStreamingFontBank*)g_bank)->CStreamingFontBank::Render(*(CWideString*)g_text, pos, 1.0f, colour, 0, 0); CHECK(!g_calls && !g_sets && !g_formats);
    printf(g_fails ? "009a25d0_TEST FAIL\n" : "009a25d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
