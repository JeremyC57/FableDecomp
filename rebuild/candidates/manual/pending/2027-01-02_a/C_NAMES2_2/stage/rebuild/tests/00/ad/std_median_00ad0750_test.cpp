// Behaviour test of 0x00AD0750, std::__median of three COptimisedVertex::CGroup with a comparison function, run on the row's own object.
// Expected from the code of Fable.exe: with a < b it is b when b < c, else c when a < c, else a. Otherwise a when a < c, else c when b < c, else b. The comparisons come in this order and no
// other is made. The address of the chosen element is returned. All 27 orders of three elements are run.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static char g_elements[3][8]; static int g_rank[3];
// STLport's choice: the calls in their order and the result
static int Model(const int* rank, char* log)
{
    log[0] = 0;
#define LESS(x, y) (strcat(log, #x "<" #y " "), rank[x] < rank[y])
    if (LESS(0, 1)) return LESS(1, 2) ? 1 : LESS(0, 2) ? 2 : 0;
    return LESS(0, 2) ? 0 : LESS(1, 2) ? 2 : 1;
#undef LESS
}
static int Index(const void* p) { for (int i = 0; i < 3; ++i) if (p == g_elements[i]) return i; return 9; }
static bool Less(const void* a, const void* b) { char s[20]; int i = Index(a), j = Index(b); sprintf(s, "%d<%d ", i, j); Log(s); return i < 3 && j < 3 && g_rank[i] < g_rank[j]; }
static bool __fastcall Compare(const void* a, const void* b) { return Less(a, b); }
extern "C" const void* __fastcall Function(const void* a, const void* b, const void* c, bool (__fastcall* compare)(const void*, const void*));
#pragma comment(linker, "/alternatename:@Function@16=??$__median@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@P6I_NABV123@0@Z@std@@YIABVCGroup@COptimisedVertex@QuadricOptimiserInternals@@ABV123@00P6I_N00@Z@Z")
int main()
{
    for (int run = 0; run < 27; ++run) {
        char want[40]; g_rank[0] = run % 3; g_rank[1] = run / 3 % 3; g_rank[2] = run / 9; int chosen = Model(g_rank, want); g_log[0] = 0;
        setjmp(g_before); const void* result = Function(g_elements[0], g_elements[1], g_elements[2], Compare); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, want) || Index(result) != chosen) { ++g_fails; printf("run %d: %s, chosen %d\n", run, g_log, Index(result)); }
    }
    printf(g_fails ? "00ad0750_TEST FAIL\n" : "00ad0750_TEST PASS\n"); return g_fails ? 1 : 0;
}
