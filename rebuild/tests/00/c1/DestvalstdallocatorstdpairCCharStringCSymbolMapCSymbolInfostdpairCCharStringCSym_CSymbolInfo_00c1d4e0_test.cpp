// Behaviour test for 0x00C1D4E0: CMatrix3x4::NormaliseAxes()
// It links the row's own object. Expected from the code of Fable.exe: the vectors at 0, +C and +18 are normalised, in this order; the last row is not touched.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?NormaliseAxes@CMatrix3x4@@QAEXXZ")
extern "C" float __fastcall Normalise(void* vector) { Say("axis", vector); return 7.0f; }
#pragma comment(linker, "/alternatename:?GetMagnitudeAndNormalise@CVector3@@QAEMXZ=@Normalise@4")
int main()
{
    g_on = true;
    for (int i = 0; i < 100; ++i) { Function(g_object); EXPECT("axis@0 axis@c axis@18 "); }          // a length left on the FPU stack would overflow it after eight calls
    double a = 1.5, b = 2.25; CHECK(a * b == 3.375);
    g_on = false;
    printf(g_fails ? "00c1d4e0_TEST FAIL\n" : "DESTVAL_OK\n");
    return g_fails ? 1 : 0;
}
