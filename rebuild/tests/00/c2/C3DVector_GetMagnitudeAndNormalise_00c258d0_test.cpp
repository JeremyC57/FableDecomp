// Behaviour test for 0x00C258D0: CVector3::GetMagnitudeAndNormalise()
// It links the row's own object. Expected from the code of Fable.exe: the length is returned and each component is multiplied with its reciprocal; for the zero vector 0 is returned and nothing written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" float __fastcall Function(float* vector);
#pragma comment(linker, "/alternatename:@Function@4=?GetMagnitudeAndNormalise@CVector3@@QAEMXZ")
static bool Near(float a, float b) { float d = a - b; return d < 1e-5f && d > -1e-5f; }
int main()
{
    g_on = true;
    static const float in[][4] = { { 3, 0, 4, 5 }, { 0, 0, -2, 2 }, { 0, -8, 0, 8 }, { 0.5f, 0, 0, 0.5f }, { 1, 2, 2, 3 }, { -2, -3, 6, 7 } };
    for (int i = 0; i < 6; ++i) { float v[5] = { 99, in[i][0], in[i][1], in[i][2], 99 }; CHECK(Near(Function(v + 1), in[i][3])); for (int k = 0; k < 3; ++k) CHECK(Near(v[k + 1], in[i][k] / in[i][3])); CHECK(v[0] == 99 && v[4] == 99); }
    float zero[3] = { 0.0f, -0.0f, 0.0f }; unsigned long before[3]; memcpy(before, zero, 12); CHECK(Function(zero) == 0.0f); CHECK(!memcmp(before, zero, 12));
    g_on = false;
    printf(g_fails ? "00c258d0_TEST FAIL\n" : "00c258d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
