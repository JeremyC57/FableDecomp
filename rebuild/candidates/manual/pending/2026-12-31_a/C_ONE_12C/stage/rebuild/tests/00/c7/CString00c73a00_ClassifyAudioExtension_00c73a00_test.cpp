// Behaviour test for 0x00C73A00 ClassifyAudioExtension: links the row's object. The string comes in ecx; .ogg gives 1, .wma 0 in any case of letters, everything else and short names 3, the test tone 2.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:?CompareNoCase@CString@@QBEHPBD@Z=@Compare@12")
#pragma comment(linker, "/alternatename:?Right@CString@@QBE?AV1@H@Z=@Right@16")
#pragma comment(linker, "/alternatename:?SafeStrlen@CString@@SGHPBD@Z=_Length@4")
#pragma comment(linker, "/alternatename:?g_ForceTestTone@@3_NA=_g_tone")
#pragma comment(linker, "/alternatename:@KindRow@4=?ClassifyAudioExtension@@YIJABVCString@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Str { const char* text; };
extern "C" long __fastcall KindRow(const Str* name);
static const Str* g_name; static Str* g_tail; static int g_live, g_made;
extern "C" {
bool g_tone = false;
int __stdcall Length(const char* t) { WANT(t == g_name->text); return t ? (int)strlen(t) : 0; }
Str* __fastcall Right(const Str* s, int, Str* out, int count) { WANT(s == g_name && count == 4); out->text = s->text + strlen(s->text) - count; ++g_live; ++g_made; g_tail = out; return out; }
int __fastcall Compare(const Str* s, int, const char* t) { WANT(s == g_tail && g_live == 1); return _stricmp(s->text, t); }
void __fastcall StringGone(Str* s) { WANT(s == g_tail); --g_live; }
}
static long Kind(const char* text) { Str s = { text }; g_name = &s; long k = KindRow(&s); WANT(g_live == 0); return k; }
int main()
{
    WANT(Kind("song.ogg") == 1 && Kind("SONG.OGG") == 1 && Kind(".ogg") == 1 && Kind("x.wma") == 0 && Kind("tune.mp3") == 3 && Kind("song.ogg.bak") == 3 && g_made == 6);
    WANT(Kind("ogg") == 3 && Kind("") == 3 && Kind(0) == 3 && g_made == 6);
    g_tone = true; WANT(Kind("song.ogg") == 2 && Kind("") == 2 && g_made == 6);
    printf(g_bad ? "00c73a00_TEST FAIL\n" : "00c73a00_TEST PASS\n");
    return g_bad ? 1 : 0;
}
