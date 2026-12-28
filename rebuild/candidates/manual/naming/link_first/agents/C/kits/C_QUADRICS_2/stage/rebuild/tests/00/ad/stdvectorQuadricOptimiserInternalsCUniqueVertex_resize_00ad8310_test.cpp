// Behaviour test for 0x00AD8310, vector<CUniqueVertex>::resize(n), linked with the row's object: it makes one default record on the stack, hands the vector,
// n and that record to resize(n, value), then destroys the record once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what, unsigned long n) { printf("FAIL %s for %lu\n", what, n); return 1; }
static char g_log[256]; static int g_watch = 0; static size_t g_used = 0;
static unsigned long g_pool[0x4000];
struct Node { unsigned char colour, pad[3]; Node* parent; Node* left; Node* right; unsigned long value; };
struct Record { unsigned char exists, pad[3]; Node* header1; unsigned long count1, compare1; Node* header2; unsigned long count2, compare2; };
static Node g_node[4]; static int g_nodes; static const void* g_vector; static unsigned long g_n; static const Record* g_record;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { strcat(g_log, size == 0x14 ? "node; " : "another size; "); return &g_node[g_nodes++ & 3]; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) strcat(g_log, "free; "); }
extern "C" void __fastcall ResizeValue(const void* self, int, unsigned long n, const Record* value)
{
    strcat(g_log, self == g_vector && n == g_n && value->header1 == &g_node[0] && value->header2 == &g_node[1] && value->count1 == 0 && value->count2 == 0 ? "resize; " : "wrong resize; ");
    g_record = value;
}
#pragma comment(linker, "/alternatename:?resize@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXIABVCUniqueVertex@QuadricOptimiserInternals@@@Z=@ResizeValue@16")
extern "C" void __fastcall Destroy(const Record* self) { strcat(g_log, self == g_record ? "destroy; " : "destroy another; "); }
#pragma comment(linker, "/alternatename:??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ=@Destroy@4")
extern "C" void __cdecl Never() { strcat(g_log, "never; "); }                                 // functions that the object names, but that resize does not reach
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@AAEXPAU?$_Rb_tree_node@K@2@@Z=_Never")
extern "C" void __fastcall Resize(void* self, int, unsigned long n);
#pragma comment(linker, "/alternatename:@Resize@12=?resize@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXI@Z")

int main()
{
    static const unsigned long N[] = { 0, 1, 3, 0x7fffffff, 0xffffffff };
    for (int i = 0; i < 5; ++i) {
        unsigned long v[3] = { 0x11111111, 0x22222222, 0x33333333 };
        g_vector = v; g_n = N[i]; g_record = 0; g_nodes = 0; g_log[0] = 0;
        g_watch = 1; Resize(v, 0, N[i]); g_watch = 0;
        if (strcmp(g_log, "node; node; resize; destroy; ") != 0) { printf("%s\n", g_log); return Fail("the calls", N[i]); }
        if (v[0] != 0x11111111 || v[1] != 0x22222222 || v[2] != 0x33333333) return Fail("the vector changed", N[i]);
    }
    printf("00ad8310_TEST PASS\n");
    return 0;
}
