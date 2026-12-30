// Behaviour test for 0x00BCD8F0: std::fill of arrays of points: the value is assigned to each array from first to last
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

extern "C" void __fastcall Function(Vector* first, Vector* last, const Vector* value);
#pragma comment(linker, "/alternatename:@Function@12=??$fill@PAV?$CArray@VC3DVector@@@@V1@@std@@YIXPAV?$CArray@VC3DVector@@@@0ABV1@@Z")

int main()
{
    static Vector out[12]; const Vector value = { 7, 8, 9 };
    for (int n = 0; n < 10; ++n) {
        int i; for (i = 0; i < 12; ++i) out[i].First = out[i].Last = out[i].End = -1;
        g_n = 0; Function(out + 1, out + 1 + n, &value); CHECK(g_n == n);
        for (i = 0; i < 12; ++i) CHECK(i >= 1 && i <= n ? out[i].First == 7 && out[i].Last == 8 && out[i].End == 9 : out[i].First == -1 && out[i].Last == -1 && out[i].End == -1);
    }
    printf(g_fails ? "00bcd8f0_TEST FAIL\n" : "00bcd8f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
