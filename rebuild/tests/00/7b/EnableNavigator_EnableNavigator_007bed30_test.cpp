// Behaviour test for 0x007BED30: NThingShot::CTCShotDefinitionBase::SetKnockDown(bool)
// The byte at +0x66 takes the argument; the bytes beside it stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_self[0x100]; static char* const self = g_self;
extern "C" void __fastcall Function(void* self, void* edx, bool knock_down);
#pragma comment(linker, "/alternatename:@Function@12=?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z")
int main()
{
    static char want[0x100]; memset(g_self, 0x55, 0x100); memset(want, 0x55, 0x100); Function(g_self, 0, true); want[0x66] = 1; CHECK(!memcmp(g_self, want, 0x100)); Function(g_self, 0, false); want[0x66] = 0; CHECK(!memcmp(g_self, want, 0x100));
    printf(g_fails ? "007bed30_TEST FAIL\n" : "OK_007bed30\n");
    return g_fails ? 1 : 0;
}
