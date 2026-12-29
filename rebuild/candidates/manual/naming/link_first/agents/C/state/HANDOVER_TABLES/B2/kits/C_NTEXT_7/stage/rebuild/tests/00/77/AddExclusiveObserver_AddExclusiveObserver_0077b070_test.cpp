// Behaviour test for 0x0077B070: CTCActivationTrigger::SetPTCReceptor(CTCActivationReceptorBase*) -- keeps the receptor at +0x0C
// Nothing else in the object changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, void* receptor);
#pragma comment(linker, "/alternatename:@Function@12=?SetPTCReceptor@CTCActivationTrigger@@QAEXPAVCTCActivationReceptorBase@@@Z")
int main()
{
    long object[16], receptor; memset(object, 0x5A, sizeof object);
    Function(object, 0, &receptor); for (int i = 0; i < 16; ++i) CHECK(object[i] == (i == 3 ? (long)&receptor : 0x5A5A5A5A));
    Function(object, 0, 0); CHECK(object[3] == 0 && object[2] == 0x5A5A5A5A && object[4] == 0x5A5A5A5A);
    printf(g_fails ? "0077b070_TEST FAIL\n" : "OK_0077b070\n");
    return g_fails ? 1 : 0;
}
