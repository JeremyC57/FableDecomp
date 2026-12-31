// Behaviour test for 0x005079C0 CWorldMap::LoadGameState(CPersistContext&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@overflow@16")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@crc@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@write@12")
#pragma comment(linker, "/alternatename:??0CRegion@@QAE@XZ=@region_ctor@4")
#pragma comment(linker, "/alternatename:??1CRegion@@QAE@XZ=@region_dtor@4")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@QAEXIABVCRegion@@@Z=@resize@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@str_ctor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@str_text@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@str_dtor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@str_assign@12")
#pragma comment(linker, "/alternatename:?TransferGameState@CRegion@@QAEXAAVCPersistContext@@@Z=@transfer@12")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@skip_space@4")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilWhitespace@CStringParser@@QAE?AVCCharString@@XZ=@read_word@12")
#pragma comment(linker, "/alternatename:?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z=@read_quoted@12")
#pragma comment(linker, "/alternatename:?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z=@find_region@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilPastString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@read_past@16")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@skip_past@12")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z=@parser_ctor@24")
#pragma comment(linker, "/alternatename:??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z=@context_ctor@32")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@base_dtor@4")
#pragma comment(linker, "/alternatename:@row@12=?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static void* g_freed[64]; static int g_frees;
extern "C" void __cdecl free(void* p) { if (g_frees < 64) g_freed[g_frees] = p; ++g_frees; }   // the program's only free: it records and keeps the block
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees && i < 64; ++i) if (g_freed[i] == p) ++n; return n; }

// strings: the object holds a number; the texts are kept here, and every one made must be destroyed once
class CCharString { public: int n; };
static char g_text[256][64]; static bool g_alive[256]; static int g_strings, g_live, g_bad; static char g_log[1024];
static void Log(const char* what, const char* text, int v) { char b[128]; sprintf(b, "%s%s%d;", what, text, v); if (strlen(g_log) + strlen(b) < sizeof g_log) strcat(g_log, b); else ++g_bad; }
static void New(CCharString* s, const char* t, int len) { if (g_strings >= 255 || len > 60) { ++g_bad; len = 0; } s->n = ++g_strings; memcpy(g_text[s->n], t, len); g_text[s->n][len] = 0; g_alive[s->n] = true; ++g_live; }
static const char* Text(const CCharString* s) { if (s->n <= 0 || s->n > 255 || !g_alive[s->n]) { ++g_bad; return ""; } return g_text[s->n]; }
struct Parser { void* vptr; char* string; int base; CCharString file; CCharString temp; void** comments; void* callback; int cursor[3]; };   // 0x28 bytes, the position at +0x20
struct Region { unsigned char a[0x18]; CCharString name; unsigned char b[0x58 - 0x1c]; };
struct Stream { void* vptr; long position, length; const unsigned char* chunk; long chunkPosition, chunkLength; void* source; };
class CPersistContext { public: void* p0; void* p1; Parser* parser; void* p3; void* p4; unsigned char f[4]; long mode; long binary; void* p8; Stream* in; void* out; template<class T> void Transfer(T& value); };
static unsigned char g_map[0x60]; static Region g_regions[8]; static CPersistContext g_context; static Region* g_default; static Parser* g_parser; static CPersistContext* g_inner; static char g_body[64]; static void* g_nodes[4]; static int g_comments, g_names; static const unsigned char* g_out = (const unsigned char*)0x7770;
extern "C" void __fastcall overflow(void*, void*, void*, long) { ++g_bad; }
extern "C" void __fastcall crc(void* t, void*, const char* key) { if (t != &g_context || *key) ++g_bad; Log("crc", "", 0); }
extern "C" void __fastcall write(void* t, void*, long v) { if (t != g_out) ++g_bad; Log("write", "", v); }
extern "C" void* __fastcall region_ctor(void* t) { if (g_default) ++g_bad; g_default = (Region*)t; return t; }
extern "C" void __fastcall region_dtor(void* t) { if (t != g_default) ++g_bad; g_default = 0; Log("~default", "", 0); }
extern "C" void __fastcall resize(Region** t, void*, unsigned n, const Region* x) { if ((unsigned char*)t != g_map + 0x2c || x != g_default || !x) ++g_bad; Log("resize", "", n); t[0] = g_regions; t[1] = g_regions + n; t[2] = g_regions + 8; }
template<> void CPersistContext::Transfer<CCharString>(CCharString& s) { if (this != &g_context) ++g_bad; if (*Text(&s)) ++g_bad; sprintf(g_text[s.n], "name%d", ++g_names); Log("name", "", g_names); }
extern "C" void* __fastcall str_ctor(CCharString* t) { New(t, "", 0); return t; }
extern "C" void* __fastcall str_text(CCharString* t, void*, const char* s, long len) { if (len != -1) ++g_bad; New(t, s, (int)strlen(s)); return t; }
extern "C" void __fastcall str_dtor(CCharString* t) { Text(t); if (t->n > 0 && t->n < 256) { g_alive[t->n] = false; --g_live; } t->n = -1; }
extern "C" void* __fastcall str_assign(CCharString* t, void*, const CCharString* s) { int i = (int)((Region*)((char*)t - 0x18) - g_regions); if (i < 0 || i > 7 || t != &g_regions[i].name) ++g_bad; Log("assign ", Text(s), i); return t; }
extern "C" void __fastcall transfer(Region* t, void*, CPersistContext* c) { int i = (int)(t - g_regions); if (i < 0 || i > 7 || t != &g_regions[i]) ++g_bad; if (c == &g_context) Log("load", "", i); else { if (c != g_inner || c->parser != g_parser) ++g_bad; Log("load ", g_body, i); } }
static char* At(Parser* p) { return p->string + p->cursor[1]; }
extern "C" long __fastcall skip_space(Parser* p) { while (*At(p) == ' ') ++p->cursor[1]; return 0; }
extern "C" void* __fastcall read_word(Parser* p, void*, CCharString* r) { char* a = At(p); while (*At(p) && *At(p) != ' ') ++p->cursor[1]; New(r, a, (int)(At(p) - a)); Log("word ", Text(r), 0); return r; }
extern "C" bool __fastcall read_quoted(Parser* p, void*, CCharString* s) { Text(s); if (*At(p) != '"') { ++g_bad; return false; } ++p->cursor[1]; char* a = At(p); while (*At(p) && *At(p) != '"') ++p->cursor[1]; int n = (int)(At(p) - a); memcpy(g_text[s->n], a, n); g_text[s->n][n] = 0; if (*At(p)) ++p->cursor[1]; return true; }
extern "C" long __fastcall find_region(void* t, void*, const CCharString* s) { if (t != g_map) ++g_bad; const char* x = Text(s); return *x == 'r' ? x[1] - '0' : *x == 'z' ? 0 : -1; }       // "r3" is region 3, "z" region 0, others unknown
extern "C" void* __fastcall read_past(Parser* p, void*, CCharString* r, const CCharString* end) { char* a = At(p); char* e = strstr(a, Text(end)); if (!e) { ++g_bad; e = a; } New(r, a, (int)(e - a)); p->cursor[1] += (int)(e - a + strlen(Text(end))); Log("past ", Text(end), 0); return r; }
extern "C" bool __fastcall skip_past(Parser* p, void*, const CCharString* end) { char* a = At(p); char* e = strstr(a, Text(end)); if (!e) { ++g_bad; e = a; } p->cursor[1] += (int)(e - a + strlen(Text(end))); Log("skip ", Text(end), 0); return true; }
extern "C" void* __fastcall parser_ctor(Parser* t, void*, const CCharString* text, void* callback, const CCharString* file, long offset) { if (g_parser || callback || *Text(file) || offset) ++g_bad; g_parser = t; strcpy(g_body, Text(text)); New(&t->file, "f", 1); New(&t->temp, "t", 1);
    void** ring = 0; for (int i = 0; i <= g_comments; ++i) { void** q = (void**)malloc(16); g_nodes[i] = q; if (!ring) { ring = q; q[0] = q[1] = q; } else { q[0] = ring; q[1] = ring[1]; ((void**)ring[1])[0] = q; ring[1] = q; } } t->comments = ring; g_frees = 0; return t; }
extern "C" void* __fastcall context_ctor(CPersistContext* t, void*, Parser* p, void* callback, unsigned defaults, void* definitions, void* symbols, void* clean) { if (p != g_parser || callback || (defaults & 0xff) != 1 || definitions || symbols || clean) ++g_bad; g_inner = t; t->parser = p; return t; }
extern "C" void __fastcall base_dtor(Parser* t) { if (t != g_parser || t->file.n != -1 || t->temp.n != -1 || g_frees != g_comments + 1) ++g_bad; for (int i = 0; i <= g_comments; ++i) if (Freed(g_nodes[i]) != 1) ++g_bad; g_parser = 0; Log("~parser", "", 0); }
extern "C" void __fastcall row(void* t, void*, CPersistContext* c);
static void Reset() { memset(g_map, 0, sizeof g_map); *(Region**)(g_map + 0x2c) = g_regions; memset(g_alive, 0, sizeof g_alive); g_strings = g_live = g_bad = g_names = 0; g_default = 0; g_parser = 0; g_inner = 0; g_log[0] = 0; memset(&g_context, 0, sizeof g_context); g_context.out = (void*)g_out; }

int main()
{
    char want[1024], b[64];
    for (int count = 0; count <= 6; ++count) {                                  // load from a binary stream
        ++g_case; Reset(); unsigned char data[4]; memcpy(data, &count, 4); Stream s = { 0, 40, 900, data, 0, 4, 0 }; g_context.mode = 2; g_context.in = &s;
        row(g_map, 0, &g_context);
        sprintf(want, "crc0;resize%d;~default0;", count); for (int i = 1; i < count; ++i) { sprintf(b, "name%d;assign name%d%d;load%d;", i, i, i, i); strcat(want, b); }
        CHECK(g_bad == 0 && g_live == 0 && g_default == 0 && strcmp(want, g_log) == 0 && s.position == 44 && s.chunk == data + 4 && s.chunkLength == 0);
    }
    ++g_case; Reset(); g_context.mode = 3; row(g_map, 0, &g_context);           // the saving mode writes the count, 0
    CHECK(g_bad == 0 && g_live == 0 && strcmp("crc0;write0;resize0;~default0;", g_log) == 0);
    static const struct { const char* name; int index; } names[4] = { { "r3", 3 }, { "z", 0 }, { "none", -1 }, { "r1", 1 } };
    const int modes[3] = { 0, 1, 4 };
    for (int m = 0; m < 3; ++m) for (int c = 0; c < 85; ++c) {                  // from a text: up to three blocks, each of four names
        ++g_case; Reset(); g_comments = c % 3; int n = c < 1 ? 0 : c < 5 ? 1 : c < 21 ? 2 : 3, k = c - (n == 0 ? 0 : n == 1 ? 1 : n == 2 ? 5 : 21); char text[256] = "  "; want[0] = 0;
        for (int i = 0; i < n; ++i, k /= 4) {
            const char* name = names[k % 4].name; int index = names[k % 4].index; sprintf(b, "REGION \"%s\" s%d END_REGION  ", name, i); strcat(text, b); strcat(want, "word REGION0;");
            if (index > 0) sprintf(b, "past END_REGION0;load  s%d %d;~parser0;", i, index); else sprintf(b, "skip END_REGION0;"); strcat(want, b);
        }
        Parser p; memset(&p, 0, sizeof p); p.string = text; g_context.mode = modes[m]; g_context.parser = &p;
        row(g_map, 0, &g_context);
        CHECK(g_bad == 0 && g_live == 0 && g_parser == 0 && strcmp(want, g_log) == 0 && p.cursor[1] == (int)strlen(text));
    }
    puts("005079c0_TEST PASS");
    return 0;
}
