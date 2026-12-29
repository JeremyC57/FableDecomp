// Behaviour test for 0x00404A90: NUISystem::CIME::ResetToDefaultSettings() -- the default colours and sizes of the input-method window
// The whole object before and after, on two fillings: only the 19 settings change.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?ResetToDefaultSettings@CIME@NUISystem@@SIXXZ")
extern "C" { unsigned char g_ime[0x60]; }
#pragma comment(linker, "/alternatename:?gIME@@3VCIME@NUISystem@@A=_g_ime")
int main()
{
    for (int k = 0; k < 2; ++k) {
        int fill = k ? 0xA5 : 0x5A; unsigned char want[0x60]; memset(want, fill, sizeof want); memset(g_ime, fill, sizeof g_ime);
        static const unsigned long words[][2] = { {0x00, 0}, {0x04, 0x404040}, {0x08, 0xFF000000}, {0x10, 0}, {0x14, 0xFFFFFFFF}, {0x18, 0xFF000000}, {0x1C, 0}, {0x20, 0xFFFF00}, {0x24, 0xFF}, {0x28, 0xFF00}, {0x2C, 0xFF0000}, {0x30, 0xFF0000}, {0x38, 0} };
        static const unsigned char bytes[][2] = { {0x0C, 24}, {0x0D, 0xA0}, {0x0E, 0}, {0x34, 0x80}, {0x3C, 2}, {0x3D, 1} };
        int i; for (i = 0; i < 13; ++i) At<unsigned long>(want + 0x0C, words[i][0]) = words[i][1]; for (i = 0; i < 6; ++i) want[0x0C + bytes[i][0]] = bytes[i][1];
        (FillStack(), Function)(); CHECK(!memcmp(g_ime, want, sizeof want));
    }
    printf(g_fails ? "00404a90_TEST FAIL\n" : "00404a90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
