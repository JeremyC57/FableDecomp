// Behaviour test for 0x0099BDB0 CWideString::GetSubString(start, end) const, linked with the row's own object: the characters from start up to end as a new
// string of its own; a piece that begins at the end of the text is a string without data; the source stays as it is.
#pragma comment(linker, "/alternatename:@Row@20=?GetSubString@CWideString@@QBE?AV1@KK@Z")
#pragma comment(linker, "/alternatename:?NoStrings@CWideString@@1JA=_g_strings")
#pragma comment(linker, "/alternatename:?_M_range_initialize@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEXPBG0ABUforward_iterator_tag@2@@Z=@FromTo@20")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
struct SData { wchar_t* Start; wchar_t* Finish; wchar_t* End; long Refs; };                      // CWideStringData
extern "C" { long g_strings = 100; }
extern "C" void __fastcall FromTo(SData* self, int, const wchar_t* first, const wchar_t* last, const void*)      // 0x0099C670: the letters from first to last become the text
{
    int n = (int)(last - first); self->Start = (wchar_t*)malloc((n + 1) * 2); memcpy(self->Start, first, n * 2); self->Start[n] = 0; self->Finish = self->Start + n; self->End = self->Finish + 1;
}
extern "C" SData** __fastcall Row(SData* const* self, int, SData** result, unsigned long start, unsigned long end);
static wchar_t g_text[] = L"Hello world"; static SData g_data = { g_text, g_text + 11, g_text + 12, 3 };
static bool Piece(unsigned long start, unsigned long end, const wchar_t* want)
{
    SData* source = &g_data; SData* got = (SData*)1; long strings = g_strings; bool good = Row(&source, 0, &got, start, end) == &got;
    good = good && source == &g_data && g_data.Refs == 3 && g_strings == strings + 1;           // one string more: the result
    if (want == 0) return good && got == 0;
    unsigned long n = (unsigned long)wcslen(want);
    return good && got != 0 && got != &g_data && got->Refs == 1 && got->Start != g_text + start && got->Finish == got->Start + n && got->End == got->Start + n + 1 && wcscmp(got->Start, want) == 0;
}
int main()
{
    NEED(Piece(0, 5, L"Hello")); NEED(Piece(6, 11, L"world")); NEED(Piece(4, 7, L"o w")); NEED(Piece(10, 11, L"d")); NEED(Piece(0, 11, L"Hello world"));
    NEED(Piece(3, 3, L""));                                                 // no characters, but data
    NEED(Piece(11, 11, 0));                                                 // the text is over at `start`
    NEED(Piece(7, 6, L"orld"));                                             // a length of -1 is the rest of the text
    SData* none = 0; SData* got = (SData*)1; long strings = g_strings;
    NEED(Row(&none, 0, &got, 0, 5) == &got && got == 0 && none == 0 && g_strings == strings + 1);
    NEED(wcscmp(g_text, L"Hello world") == 0);
    return Done("0099bdb0_TEST PASS");
}
