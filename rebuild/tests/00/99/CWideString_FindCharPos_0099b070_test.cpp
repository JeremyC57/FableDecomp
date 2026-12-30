// Behaviour test for 0x0099B070 CWideString::FindCharPos(wchar_t) const, linked with the row's own object: the place of the first such character, or -1;
// a string without data reads as the empty text (CWideString::NullChar).
#pragma comment(linker, "/alternatename:@Row@12=?FindCharPos@CWideString@@QBEJG@Z")
#pragma comment(linker, "/alternatename:?NoStrings@CWideString@@1JA=_g_strings")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:?_M_range_initialize@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEXPBG0ABUforward_iterator_tag@2@@Z=_Unexpected")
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
struct SData { const wchar_t* Start; const wchar_t* Finish; const wchar_t* End; long Refs; };   // CWideStringData
extern "C" { long g_strings; }
extern "C" long __fastcall Row(const SData* const* self, int, wchar_t ch);
int main()
{
    static const wchar_t text[] = L"abcabc\x0416z"; SData data = { text, text + 8, text + 9, 1 }; const SData* string = &data; const SData* none = 0;
    NEED(Row(&string, 0, L'a') == 0); NEED(Row(&string, 0, L'c') == 2); NEED(Row(&string, 0, L'z') == 7); NEED(Row(&string, 0, (wchar_t)0x416) == 6);
    NEED(Row(&string, 0, (wchar_t)0x16) == -1); NEED(Row(&string, 0, L'x') == -1); NEED(Row(&string, 0, 0) == 8);
    NEED(Row(&none, 0, L'a') == -1); NEED(Row(&none, 0, L'q') == -1); NEED(Row(&none, 0, 0) == 0);
    NEED(data.Refs == 1 && data.Start == text && string == &data);
    return Done("0099b070_TEST PASS");
}
