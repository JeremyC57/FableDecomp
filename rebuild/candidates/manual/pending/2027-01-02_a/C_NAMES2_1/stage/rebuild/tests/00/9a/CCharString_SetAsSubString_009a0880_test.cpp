// Behaviour test of 0x009A0880, CCharString::SetString(const char*, long), run on the row's own object.
// Expected from the code of Fable.exe: a held block loses one reference and goes back with the last one, before the new text is read. A null or an empty text leaves the string without a block. Any other
// text gives a new block with one reference, made from the first characters, or from the whole text when the length is -1.
#include <cstdio>
#include <cstring>
#include <malloc.h>
#pragma pack(push, 1)
struct Data { char* Text; unsigned long Length; unsigned long Size; unsigned char Fast; long References; };   // CCharStringData, 17 bytes
#pragma pack(pop)
static Data g_pool[8]; static char g_texts[8][16]; static int g_used, g_fails; static char g_log[160];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static const char* Number(void* p) { static char s[8]; int i = (int)((Data*)p - g_pool); sprintf(s, "%d ", i); return i >= 0 && i < 8 && &g_pool[i] == p ? s : "? "; }
void* __cdecl operator new(unsigned int size) { Log(size == 17 ? "new " : "new-wrong "); if (g_used == 8) return 0; memset(&g_pool[g_used], 0x5A, 17); return &g_pool[g_used++]; }
void __cdecl operator delete(void* p) { Log("delete "); Log(Number(p)); ((Data*)p)->Text = 0; }
void __cdecl operator delete[](void* p) { for (int i = 0; i < 8; ++i) if (p == g_texts[i]) { Log("text "); g_texts[i][0] = '!'; return; } Log("text? "); }
static void Fill(Data* d, const char* text, unsigned long n) { int i = (int)(d - g_pool); d->Text = g_texts[i]; memcpy(d->Text, text, n); d->Text[n] = 0; d->Length = n; d->Size = 16; }
// the constructors of CBasicString<char>: the whole text, or (by SetString) the first characters
extern "C" void* __fastcall StubWhole(Data* d, int, const char* text) { Log("whole "); Fill(d, text, (unsigned long)strlen(text)); return d; }
extern "C" void __fastcall StubPart(Data* d, int, const char* text, unsigned long n) { Log("part "); Fill(d, text, n); }
#pragma comment(linker, "/alternatename:??0?$CBasicString@D@@QAE@PBD@Z=@StubWhole@12")
#pragma comment(linker, "/alternatename:?SetString@?$CBasicString@D@@IAEXPBDK@Z=@StubPart@16")
long g_strings; char g_nullText[4];
#pragma comment(linker, "/alternatename:?NoStrings@CCharString@@1JA=?g_strings@@3JA")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=?g_nullText@@3PADA")
extern "C" void __fastcall Function(Data** self, int, const char* text, long length);
#pragma comment(linker, "/alternatename:@Function@16=?SetString@CCharString@@IAEXPBDJ@Z")
static void Run(const char* what, Data*& string, const char* text, long length, const char* log, const char* want)
{
    Data* words[3] = { g_pool, string, g_pool }; g_log[0] = 0;
    char* level = (char*)_alloca(16); Function(&words[1], 0, text, length); if (level - (char*)_alloca(16) != 16) Log("stack "); string = words[1];
    bool good = want ? string && string->References == 1 && !strcmp(string->Text, want) && string->Length == strlen(want) : string == 0;
    if (!good || strcmp(g_log, log) || words[0] != g_pool || words[2] != g_pool || g_strings) { ++g_fails; printf("%s: %s\n", what, g_log); }
}
int main()
{
    Data* s = 0; Run("first text", s, "abcdef", 3, "new part ", "abc"); Run("another text", s, "xyz", 2, "text delete 0 new part ", "xy"); Data* shared = s; if (s) s->References = 3;
    Run("shared block", s, "whole", -1, "new whole ", "whole"); if (shared->References != 2 || strcmp(shared->Text, "xy")) { ++g_fails; printf("shared block: %ld\n", shared->References); }
    Run("empty text", s, "", 5, "text delete 2 ", 0); Run("empty text again", s, "", -1, "", 0); Run("no characters", s, "abc", 0, "new part ", ""); Run("null text", s, 0, 5, "text delete 3 ", 0); Run("null text again", s, 0, -1, "", 0);
    printf(g_fails ? "009a0880_TEST FAIL\n" : "009a0880_TEST PASS\n"); return g_fails ? 1 : 0;
}
