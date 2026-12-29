// Behaviour test for 0x004AE9C0: CNetworkClient::WaitForSync() -- does nothing
// Many calls: the object stays as it was and the stack stays level (a call that left bytes on it would run out of stack).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?WaitForSync@CNetworkClient@@QAEXXZ")
static unsigned char g_object[0x40];
int main()
{
    int i; for (i = 0; i < 0x40; ++i) g_object[i] = (unsigned char)(i * 7 + 1);
    for (i = 0; i < 1000000; ++i) Function(g_object);
    for (i = 0; i < 0x40; ++i) CHECK(g_object[i] == (unsigned char)(i * 7 + 1));
    printf(g_fails ? "004ae9c0_TEST FAIL\n" : "OK_004ae9c0\n");
    return g_fails ? 1 : 0;
}
