// Behaviour test for 0x007305F0: CTCDoor::PostVandalismCrimeIfDestroyed() const
// No definition gives false; with one its flag at +0x38 decides.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
extern "C" char __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PostVandalismCrimeIfDestroyed@CTCDoor@@QBE_NXZ")
int main()
{
    static char def[0x40]; memset(def, 1, sizeof def); CHECK(Function(g_self) == 0); At<void*>(g_self, 0x20) = def; CHECK(Function(g_self) == 1); def[0x38] = 0; CHECK(Function(g_self) == 0); memset(def, 0, sizeof def); def[0x38] = 1; CHECK(Function(g_self) == 1);
    printf(g_fails ? "007305f0_TEST FAIL\n" : "VANDAL_OK\n");
    return g_fails ? 1 : 0;
}
