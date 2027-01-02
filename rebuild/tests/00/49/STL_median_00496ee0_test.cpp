// Behaviour test of 0x00496EE0, std::__median of three wide strings under CCaseInsensitiveStringCompare, run on the row's own object.
// Expected from the code of Fable.exe: with a < b it is b when b < c, else c when a < c, else a. Otherwise a when a < c, else c when b < c, else b. The comparisons come in this order and no
// other is made. The address of the chosen element is returned. Each comparison
// takes the text of the second string first and compares without regard to case. All 125 choices of three out of five texts are run.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
#include <wchar.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
struct String { const wchar_t* Text; };
static String g_strings[3]; static const wchar_t* const g_texts[5] = { L"", L"Beta", L"alpha", L"ALPHA", L"beta1" }; static const int g_ranks[5] = { 0, 2, 1, 1, 3 };
// STLport's choice: the calls in their order and the result
static int Model(const int* rank, char* log)
{
    log[0] = 0;
#define LESS(x, y) (strcat(log, #x "<" #y " "), rank[x] < rank[y])
    if (LESS(0, 1)) return LESS(1, 2) ? 1 : LESS(0, 2) ? 2 : 0;
    return LESS(0, 2) ? 0 : LESS(1, 2) ? 2 : 1;
#undef LESS
}
extern "C" const wchar_t* __fastcall StubText(const String* s) { char t[10]; sprintf(t, "%d ", (int)(s - g_strings)); Log(t); return s->Text; }
#pragma comment(linker, "/alternatename:?GetAsCharArray@CWideString@@QBEPBGXZ=@StubText@4")
extern "C" const String* __fastcall Function(const String* a, const String* b, const String* c, unsigned long compare);
#pragma comment(linker, "/alternatename:@Function@16=??$__median@VCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIABVCWideString@@ABV1@00VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z")
int main()
{
    for (int run = 0; run < 125; ++run) {
        int which[3] = { run % 5, run / 5 % 5, run / 25 }, rank[3]; char calls[40], want[40]; for (int i = 0; i < 3; ++i) { g_strings[i].Text = g_texts[which[i]]; rank[i] = g_ranks[which[i]]; }
        int chosen = Model(rank, calls), n = 0; for (const char* p = calls; *p; p += 4) { want[n++] = p[2]; want[n++] = ' '; want[n++] = p[0]; want[n++] = ' '; } want[n] = 0; g_log[0] = 0;
        setjmp(g_before); const String* result = Function(&g_strings[0], &g_strings[1], &g_strings[2], 0x77A55A77); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, want) || result != &g_strings[chosen]) { ++g_fails; printf("run %d: %s, chosen %d\n", run, g_log, (int)(result - g_strings)); }
    }
    printf(g_fails ? "00496ee0_TEST FAIL\n" : "00496ee0_TEST PASS\n"); return g_fails ? 1 : 0;
}
