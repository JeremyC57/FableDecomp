// Behaviour test for 0x00764E90: std::__copy of arrays of points: each array is assigned to its place, first to last; the end of the output is returned
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Vector { long First, Last, End; }; static int g_n;
extern "C" Vector* __fastcall Assign(Vector* self, void*, const Vector* other) { *self = *other; ++g_n; return self; }
#pragma comment(linker, "/alternatename:??4?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")

extern "C" Vector* __fastcall Function(Vector* first, Vector* last, Vector* out, int tag, long* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z")

int main()
{
    static Vector in[12], out[12];
    for (int n = 0; n < 10; ++n) for (int overlap = 0; overlap < 2; ++overlap) {
        int i; for (i = 0; i < 12; ++i) { in[i].First = 100 + i; in[i].Last = 200 + i; in[i].End = 300 + i; out[i].First = out[i].Last = out[i].End = -1; }
        Vector* to = overlap ? in : out + 1; g_n = 0; CHECK(Function(in + 1, in + 1 + n, to, 0, 0) == to + n && g_n == n);   // overlap: one place down, right only when it goes from the first to the last
        for (i = 0; i < n; ++i) CHECK(to[i].First == 101 + i && to[i].Last == 201 + i && to[i].End == 301 + i);
        CHECK(overlap ? in[n].First == 100 + n : out[0].First == -1 && out[n + 1].First == -1);
    }
    printf(g_fails ? "00764e90_TEST FAIL\n" : "00764e90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
