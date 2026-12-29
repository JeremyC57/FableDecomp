// Behaviour test for 0x00491AD2: CSubtitleRenderer::ProcessEmbeddedHighlightTags()
// Names in angle brackets become quoted names with a highlight each: where it starts, the part behind a line break as a second highlight, and the place on the screen from the measures of the font. All strings and parsers are given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Str { unsigned short* First; unsigned short* Last; unsigned short* End; long References; }; static int g_live, g_parsers; static bool g_emptyIsNull;
static Str* Make(const unsigned short* s, int n) { if (!n && g_emptyIsNull) return 0; Str* r = (Str*)malloc(sizeof(Str)); r->First = (unsigned short*)malloc(2 * n + 2); memcpy(r->First, s, 2 * n); r->First[n] = 0; r->Last = r->First + n; r->End = r->Last + 1; r->References = 1; return r; }
static int Length(Str* s) { return s ? s->Last - s->First : 0; }
static const unsigned short g_null[1] = { 0 }; static const unsigned short* Chars(Str* s) { return s ? s->First : g_null; }
static Str* Wide(const char* s) { unsigned short w[80]; int n; for (n = 0; s[n]; ++n) w[n] = s[n] == '|' ? 10 : (unsigned char)s[n]; return Make(w, n); }
static const char* Narrow(Str* s) { static char b[4][80]; static int at; char* r = b[at++ & 3]; int n = Length(s), i; for (i = 0; i < n; ++i) r[i] = s->First[i] == 10 ? '|' : (char)s->First[i]; r[n] = 0; return r; }
static Str* Join(const unsigned short* a, int m, const unsigned short* b, int n) { unsigned short w[160]; memcpy(w, a, 2 * m); memcpy(w + m, b, 2 * n); return Make(w, m + n); }
extern "C" void* __fastcall EmptyWide(Str** p) { *p = Make(g_null, 0); ++g_live; return p; }
extern "C" void* __fastcall CopyWide(Str** p, void*, Str** q) { *p = Make(Chars(*q), Length(*q)); ++g_live; return p; }
extern "C" void* __fastcall AssignWide(Str** p, void*, Str** q) { *p = Make(Chars(*q), Length(*q)); return p; }
extern "C" void __fastcall EndWide(Str** p) { *p = (Str*)0x11; --g_live; }
extern "C" long __fastcall FindWide(Str** p, void*, long c) { int i; for (i = 0; i < Length(*p); ++i) if ((*p)->First[i] == (unsigned short)c) return i; return -1; }
extern "C" void* __fastcall PartWide(Str** p, void*, Str** result, unsigned long first, unsigned long end) { unsigned long n = Length(*p); if (end > n) end = n; *result = first < end ? Make((*p)->First + first, end - first) : Make(g_null, 0); ++g_live; return result; }
extern "C" bool __fastcall Differs(Str** p, void*, const unsigned short* s) { CHECK(!*s); return Length(*p) != 0; }
extern "C" long __fastcall LengthWide(Str** p) { return Length(*p); }
extern "C" const unsigned short* __fastcall CharsWide(Str** p) { return Chars(*p); }
extern "C" void* __fastcall AddWide(Str** result, Str** a, Str** b) { *result = Join(Chars(*a), Length(*a), Chars(*b), Length(*b)); ++g_live; return result; }
extern "C" void* __fastcall AddChars(Str** result, Str** a, const unsigned short* b) { CHECK(b[0] == 39 && !b[1]); *result = Join(Chars(*a), Length(*a), b, 1); ++g_live; return result; }
extern "C" void* __fastcall AddFirst(Str** result, const unsigned short* a, Str** b) { CHECK(a[0] == 39 && !a[1]); *result = Join(a, 1, Chars(*b), Length(*b)); ++g_live; return result; }
extern "C" long __fastcall CountWide(Str** p, unsigned short c) { int i, n = 0; CHECK(c == 10); for (i = 0; i < Length(*p); ++i) if ((*p)->First[i] == c) ++n; return n; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@EmptyWide@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyWide@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignWide@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndWide@4")
#pragma comment(linker, "/alternatename:?FindCharPos@CWideString@@QBEJG@Z=@FindWide@12")
#pragma comment(linker, "/alternatename:?GetSubString@CWideString@@QBE?AV1@KK@Z=@PartWide@20")
#pragma comment(linker, "/alternatename:??9CWideString@@QBE_NPBG@Z=@Differs@12")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@LengthWide@4")
#pragma comment(linker, "/alternatename:?GetAsCharArray@CWideString@@QBEPBGXZ=@CharsWide@4")
#pragma comment(linker, "/alternatename:??BCWideString@@QBEPBGXZ=@CharsWide@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@AddWide@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@AddChars@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@PBGABV0@@Z=@AddFirst@12")
#pragma comment(linker, "/alternatename:?GetNumberOfCharactersOfTypeInString@@YIJABVCWideString@@G@Z=@CountWide@8")
class CSubtitleRenderer { public: class CEmbeddedHighlight; };
namespace std { struct __false_type; template<class T> void __fastcall __destroy_aux(T first, T last, const __false_type&);
template<> void __fastcall __destroy_aux(CSubtitleRenderer::CEmbeddedHighlight* first, CSubtitleRenderer::CEmbeddedHighlight* last, const __false_type&) { g_live -= ((char*)last - (char*)first) / 20; }   // when push_back moves the records to a bigger block
 template<class T> class char_traits; template<class T> class allocator; template<class C, class R, class A> class basic_string;
template<class C, class R, class A> bool __cdecl operator==(const basic_string<C, R, A>& a, const C* b);
template<> bool __cdecl operator==(const basic_string<unsigned short, char_traits<unsigned short>, allocator<unsigned short> >& a, const unsigned short* b) { CHECK(!*b); return Length((Str*)&a) == 0; } }
struct Text8 { const char* Chars; long Length; }; static Text8 g_text8[2]; static int g_live8; extern "C" { char g_null8 = 0; }
extern "C" void* __fastcall MakeText(Text8** p, void*, const char* s, long n) { CHECK(n == -1); g_text8[0].Chars = s; g_text8[0].Length = strlen(s); *p = g_text8; ++g_live8; return p; }
extern "C" void* __fastcall ToText(Str** p, void*, Text8** result) { g_text8[1].Chars = Narrow(*p); g_text8[1].Length = Length(*p); *result = *p ? g_text8 + 1 : 0; ++g_live8; return result; }
extern "C" void __fastcall EndText(Text8** p) { --g_live8; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@ToText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndText@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null8")
struct Parser { const unsigned short* Text; unsigned long At; long Rest[2]; };
extern "C" void* __fastcall MakeParser(Parser* p, void*, const unsigned short* s) { p->Text = s; p->At = 0; ++g_parsers; return p; }
extern "C" void* __fastcall ReadLine(Parser* p, void*, Str** result, long c) { CHECK((unsigned short)c == 10); unsigned long a = p->At; while (p->Text[p->At] && p->Text[p->At] != 10) ++p->At; *result = Make(p->Text + a, p->At - a); ++g_live; return result; }
extern "C" long __fastcall SkipSpace(Parser* p) { while (p->Text[p->At] == 32 || p->Text[p->At] == 10) ++p->At; return 0; }
extern "C" void __fastcall EndParser(Parser* p) { p->Text = 0; --g_parsers; }
#pragma comment(linker, "/alternatename:??0CWStringParser@@QAE@PBG@Z=@MakeParser@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@G@Z=@ReadLine@16")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CWStringParser@@QAEJXZ=@SkipSpace@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndParser@4")
struct Highlight { Str* Text; long At; float X, Y; bool Split; }; struct Highlights { Highlight* First; Highlight* Last; Highlight* End; }; struct Names { Str** First; Str** Last; Str** End; };
static char g_self[0x100], g_def[0x600]; static void* g_fontTable[4]; static void** g_font = g_fontTable; static float g_lineHeight; static int g_break; static char g_display;
extern "C" { void* g_displayPointer = &g_display; double g_screenHeight = 480.0; bool g_left; }
extern "C" void* __fastcall Erase(Highlights* p, void*, Highlight* first, Highlight* last) { CHECK(p == (Highlights*)(g_self + 0xC4) && first == p->First && last == p->Last); g_live -= last - first; p->Last = first; return first; }
extern "C" void __fastcall PushName(Names* p, void*, Str** s) { CHECK(p == (Names*)(g_self + 0xD0)); CopyWide(p->Last++, 0, s); }
extern "C" void* __fastcall GetDef() { return g_def; }
extern "C" void* __fastcall Dimensions(void* p, void*, long* result) { CHECK(p == &g_display); result[0] = 660; result[1] = 9999; return result; }
extern "C" float __fastcall BarHeight(void* p) { CHECK(p == g_self); return 70.0f; }
extern "C" float __fastcall ToVX(float x) { return x * 0.5f; }
extern "C" float __fastcall ToVY(float y) { return y * 2.0f; }
extern "C" float __fastcall ToAX(float x) { return x * 2.0f; }
extern "C" void __fastcall Format(void* p, void*, const float* area, void* font, Str** text, Str** result, float* window)
{
    char s[120]; CHECK(p == g_self && font == &g_font); sprintf(s, "format(%g,%g,%g,%g:%s)", area[0], area[1], area[2], area[3], Narrow(*text)); Log(s);
    unsigned short feed = 10; Str* first; int n = Length(*text); if (g_break < 0) *result = Make(Chars(*text), n); else { first = Join(Chars(*text), g_break, &feed, 1); *result = Join(first->First, g_break + 1, Chars(*text) + g_break, n - g_break); }
    window[0] = 10.0f; window[1] = 1000.0f; window[2] = 110.0f; window[3] = 2000.0f;
}
extern "C" void* __fastcall Extents(void* p, void*, float* result, Str** text, long flag) { CHECK(p == &g_font && (flag & 0xff) == 0); char s[100]; int i, lines = 1; for (i = 0; i < Length(*text); ++i) if ((*text)->First[i] == 10) ++lines; sprintf(s, "extents(%s)", Narrow(*text)); Log(s); result[0] = 10.0f * Length(*text); result[1] = g_lineHeight * lines; return result; }
extern "C" float __fastcall StringWidth(void* p, void*, Str** text) { char s[100]; CHECK(p == &g_font); sprintf(s, "width(%s)", Narrow(*text)); Log(s); return 10.0f * Length(*text); }
static float __fastcall FontHeight(void* p) { CHECK(p == &g_font); Log("height"); return 16.0f; }
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?erase@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@QAEPAVCEmbeddedHighlight@CSubtitleRenderer@@PAV34@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEXABVCWideString@@@Z=@PushName@12")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@GetDef@0")
#pragma comment(linker, "/alternatename:?GetRenderTargetDimensions@CDisplayManager@@QAE?BVC2DExtentsI@@XZ=@Dimensions@12")
#pragma comment(linker, "/alternatename:?GetBlackBarHeight@CSubtitleRenderer@@ABEMXZ=@BarHeight@4")
#pragma comment(linker, "/alternatename:?GFAXToVX@@YIMM@Z=@ToVX@4")
#pragma comment(linker, "/alternatename:?GFAYToVY@@YIMM@Z=@ToVY@4")
#pragma comment(linker, "/alternatename:?GFVXToAX@@YIMM@Z=@ToAX@4")
#pragma comment(linker, "/alternatename:?FormatTextForVWindow@CSubtitleRenderer@@ABEXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@AAV2@@Z=@Format@28")
#pragma comment(linker, "/alternatename:?GetStringExtents@CFontBank@@QBE?AVC2DExtentsF@@ABVCWideString@@_N@Z=@Extents@20")
#pragma comment(linker, "/alternatename:?GetStringWidth@CFontBank@@QBEMABVCWideString@@@Z=@StringWidth@12")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_g_displayPointer")
#pragma comment(linker, "/alternatename:?VIRTUAL_SCREEN_HEIGHT@@3NA=_g_screenHeight")
#pragma comment(linker, "/alternatename:?g_bLeftAlignText@@3_NA=_g_left")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ProcessEmbeddedHighlightTags@CSubtitleRenderer@@AAEXXZ")
static Str* g_name[8];
static void Run(const char* text, int feed, bool left, float lineHeight, const char* name0 = 0, const char* name1 = 0, const char* name2 = 0)
{
    memset(g_self, 0x55, sizeof g_self); g_break = feed; g_left = left; g_lineHeight = lineHeight; At<Str*>(g_self, 0x5C) = Wide(text); At<void*>(g_self, 0x80) = &g_font;
    Highlights* h = (Highlights*)(g_self + 0xC4); h->First = (Highlight*)malloc(sizeof(Highlight)); h->First->Text = Wide("old"); h->First->At = 40; h->Last = h->End = h->First + 1;
    Names* n = (Names*)(g_self + 0xD0); n->First = n->Last = g_name; n->End = g_name + 8; if (name0) *n->Last++ = Wide(name0); if (name1) *n->Last++ = Wide(name1); if (name2) *n->Last++ = Wide(name2);
    int names = n->Last - n->First; g_live = 1; Function(g_self); CHECK(g_live == (n->Last - n->First) - names + (h->Last - h->First) && g_live8 == 0 && g_parsers == 0);
}
static void Is(const char* text, const char* names, int count) { Names* n = (Names*)(g_self + 0xD0); char s[80]; s[0] = 0; for (Str** p = n->First; p != n->Last; ++p) { strcat(s, Narrow(*p)); strcat(s, ";"); } CHECK(!strcmp(s, names)); CHECK(!strcmp(Narrow(At<Str*>(g_self, 0x5C)), text)); Highlights* h = (Highlights*)(g_self + 0xC4); CHECK(h->Last - h->First == count); }
static void Has(int i, const char* text, long at, float x, float y, bool split) { Highlight& h = At<Highlight*>(g_self, 0xC4)[i]; CHECK(!strcmp(Narrow(h.Text), text)); CHECK(h.At == at); CHECK(h.X == x); CHECK(h.Y == y); CHECK(h.Split == split); }
int main()
{
    int i; for (i = 0; i < 4; ++i) g_fontTable[i] = (void*)Wrong; g_fontTable[2] = (void*)FontHeight; At<float>(g_def, 0x5A4) = 20.0f; At<float>(g_def, 0x5A8) = 30.0f; At<float>(g_def, 0x5AC) = 60.0f; At<float>(g_def, 0x5B0) = 50.0f;
    for (i = 0; i < 2; ++i) {
        g_emptyIsNull = i != 0;
        Run("plain > text", -1, false, 16.0f); EXPECT(""); Is("plain > text", "", 0);
        Run("a <b", -1, false, 16.0f); EXPECT(""); Is("a <b", "", 0);
        Run("a <> <b>", -1, false, 16.0f); EXPECT(""); Is("a <> <b>", "", 0);
        Run("x 'Q'", -1, false, 16.0f, "", "zz", "'Q'"); EXPECT(""); Is("x 'Q'", ";zz;'Q';", 0);
        Run("Press <A> now", -1, false, 16.0f); EXPECT("format(10,400,40,440:Press 'A' now) extents(Press ) extents(Press ) height width(Press 'A' now) "); Is("Press 'A' now", "'A';", 1); Has(0, "'A'", 6, 95.0f, -1.0f, false);
        Run("<B> or <B>", 8, false, 16.0f); EXPECT("format(10,400,40,440:'B' or 'B') extents() extents() height width('B' or ') extents('B' or ) extents('B' or ) height width('B' or ') extents('B' or '|B) extents(B) height width(B') "); Is("'B' or 'B'", "'B';'B';", 3);
        Has(0, "'B'", 0, 60.0f, -1.0f, false); Has(1, "'", 7, 130.0f, -1.0f, false); Has(2, "B'", 10, 90.0f, 14.0f, true);
        Run("ab <C>", 3, false, 1.0f); EXPECT("format(10,400,40,440:ab 'C') extents(ab ) extents(ab ) width(ab |'C') extents(ab |') extents(') width('C') "); Is("ab 'C'", "'C';", 2); Has(0, "", 3, 95.0f, 0.0f, false); Has(1, "'C'", 5, 85.0f, 0.0f, true);
        Run("(HC)Go <X>", -1, true, 16.0f); EXPECT("format(10,400,40,440:(HC)Go 'X') extents(Go ) extents(Go ) height "); Is("(HC)Go 'X'", "'X';", 1); Has(0, "'X'", 7, 30.0f, -1.0f, false);
    }
    printf(g_fails ? "00491ad2_TEST FAIL\n" : "00491ad2_TEST PASS\n");
    return g_fails ? 1 : 0;
}
