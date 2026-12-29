// Behaviour test for 0x00731BE0: CTCSpotLight::SetAngle(float) -- writes the angle into the light information (+0x10) and marks it as overridden (+0x1C)
// Nothing else changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, float angle);
#pragma comment(linker, "/alternatename:@Function@12=?SetAngle@CTCSpotLight@@QAEXM@Z")
int main()
{
    unsigned char light[0x40]; float info[8]; int i; memset(light, 0, sizeof light); for (i = 0; i < 8; ++i) info[i] = 7.0f; At<float*>(light, 0x10) = info;
    Function(light, 0, 0.75f); CHECK(info[0] == 0.75f && light[0x1C] == 1); for (i = 1; i < 8; ++i) CHECK(info[i] == 7.0f); for (i = 0; i < 0x40; ++i) CHECK(i == 0x1C || (i >= 0x10 && i < 0x14) || !light[i]);
    Function(light, 0, -2.5f); CHECK(info[0] == -2.5f && light[0x1C] == 1);
    printf(g_fails ? "00731be0_TEST FAIL\n" : "00731be0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
