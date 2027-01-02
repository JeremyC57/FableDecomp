// Behaviour test of 0x00497740, std::__introsort_loop of wide strings under CCaseInsensitiveStringCompare, run on the row's own object.
// Expected from the code of Fable.exe: while more than 16 strings are left: at depth 0 the whole rest goes to __partial_sort(first, last, last) and the loop ends. Otherwise the depth goes down, a copy of
// the median of the first, the middle and the last string is given to __unguarded_partition, the part behind the cut is done by a call of the function itself with the lower depth, and the loop goes on
// with the part before the cut. The four callees are stand-ins that write down their arguments; a model of the loop gives the expected list. Run for 0 to 70 strings, depths 0 to 4 and three ways to cut.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[20000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
class CWideString { public: unsigned long Value; };
typedef CWideString String;
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { public: unsigned char Tag; }; }
namespace std { template <class _Tp, class _Compare> const _Tp& __fastcall __median(const _Tp&, const _Tp&, const _Tp&, _Compare); }
static String g_strings[80]; static int g_way, g_cuts;
static void Logn(const char* text, const String* a, const String* b, const String* c) { char s[80]; sprintf(s, "%s %d %d %d|", text, (int)(a - g_strings), (int)(b - g_strings), c ? (int)(c - g_strings) : -1); Log(s); }
static void Compare(unsigned long compare) { if ((compare & 0xFF) != 0x77) Log("comparator-wrong|"); }
static int Cut(int first, int last) { int n = last - first; ++g_cuts; return first + (g_way == 0 ? n / 2 : g_way == 1 ? n - 1 - g_cuts % 3 : 1 + g_cuts % 20 % n); }
template <> const CWideString& __fastcall std::__median(const CWideString& a, const CWideString& b, const CWideString& c, NGameComponentHelpers::CCaseInsensitiveStringCompare compare) { Logn("median", &a, &b, &c); Compare(compare.Tag); return b; }
extern "C" String* __fastcall StubCopy(String* self, int, const String* other) { Logn("copy", other, other, 0); self->Value = other->Value; return self; }
extern "C" String* __fastcall StubPartition(String* first, String* last, String pivot, unsigned long compare) { Logn("partition", first, last, &g_strings[pivot.Value]); Compare(compare); return &g_strings[Cut((int)(first - g_strings), (int)(last - g_strings))]; }
extern "C" void __fastcall StubPartial(String* first, String* middle, String* last, String* type, unsigned long compare) { Logn("partial", first, middle, last); Compare(compare); if (type) Log("type-wrong|"); }
extern "C" void __fastcall StubEnd(String*) { Log("destructor|"); }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@StubCopy@12")
#pragma comment(linker, "/alternatename:?__unguarded_partition@@YIPAVCWideString@@PAV1@0V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z=@StubPartition@16")
#pragma comment(linker, "/alternatename:?__partial_sort@@YIXPAVCWideString@@000VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z=@StubPartial@20")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StubEnd@4")
extern "C" void __fastcall Function(String* first, String* last, String* type, int depth, unsigned long compare);
#pragma comment(linker, "/alternatename:@Function@20=?__introsort_loop@@YIXPAVCWideString@@00HVCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z")
static void Model(int first, int last, int depth)
{
    for (; last - first > 16; ) {
        if (!depth--) { Logn("partial", &g_strings[first], &g_strings[last], &g_strings[last]); return; }
        int middle = first + (last - first) / 2; Logn("median", &g_strings[first], &g_strings[middle], &g_strings[last - 1]); Logn("copy", &g_strings[middle], &g_strings[middle], 0); Logn("partition", &g_strings[first], &g_strings[last], &g_strings[middle]);
        int cut = Cut(first, last); Model(cut, last, depth); last = cut;
    }
}
int main()
{
    static char want[sizeof g_log]; for (int i = 0; i < 80; ++i) g_strings[i].Value = i;
    for (int run = 0; run < 71 * 5 * 3; ++run) {
        int count = run % 71, depth = run / 71 % 5; g_way = run / 355; g_cuts = 0; g_log[0] = 0; Model(3, 3 + count, depth); strcpy(want, g_log); g_cuts = 0; g_log[0] = 0;
        setjmp(g_before); Function(&g_strings[3], &g_strings[3 + count], 0, depth, 0x77A55A77); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, want)) { if (++g_fails < 4) printf("count %d, depth %d, way %d: %.300s, not %.300s\n", count, depth, g_way, g_log, want); }
    }
    printf(g_fails ? "00497740_TEST FAIL\n" : "00497740_TEST PASS\n"); return g_fails ? 1 : 0;
}
