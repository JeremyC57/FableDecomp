// Behaviour test of 0x00C259C0, run on the object of the row: the destructor of PKCThreadManager runs once, the block is freed only when bit 0 of the flags is set, the object comes back
#include "libpk/PKCThreadManager.h"
#include <stdio.h>
#include <string.h>
static int g_fails; static long g_raw[5]; static bool g_on; static char g_log[16];   // g_on: the C library frees blocks of its own
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("00c259c0 line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GPKCThreadManager@@QAEPAXI@Z")   // the test cannot spell the compiler's name
PKCThreadManager::~PKCThreadManager() { CHECK((long*)this == g_raw + 1); strcat(g_log, "x"); }
PKCSemaphore::~PKCSemaphore() { }
void __cdecl operator delete(void* block) { if (g_on) { CHECK(block == g_raw + 1); strcat(g_log, "d"); } }
int main()
{
    g_on = true;
    for (int flags = 0; flags < 6; ++flags) {
        for (int i = 0; i < 5; ++i) g_raw[i] = 0x5A5A5A00 + i;
        g_log[0] = 0; CHECK(Function(g_raw + 1, 0, flags) == g_raw + 1); CHECK(strcmp(g_log, (flags & 1) ? "xd" : "x") == 0);
        for (int k = 0; k < 5; ++k) CHECK(g_raw[k] == 0x5A5A5A00 + k);
    }
    g_on = false;
    if (g_fails) { printf("00c259c0_TEST FAIL\n"); return 1; }
    printf("PASS_00c259c0\n");
    return 0;
}
