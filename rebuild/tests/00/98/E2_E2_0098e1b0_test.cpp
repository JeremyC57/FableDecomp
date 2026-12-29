// Behaviour test for 0x0098E1B0: CThreadedFileManager::ProcessDirtyDiscError() -- does nothing
// Many calls: the object stays as it was and the stack stays level (a call that left bytes on it would run out of stack).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?ProcessDirtyDiscError@CThreadedFileManager@@SIXXZ")
static unsigned char g_object[0x40];
int main()
{
    int i; for (i = 0; i < 0x40; ++i) g_object[i] = (unsigned char)(i * 7 + 1);
    for (i = 0; i < 1000000; ++i) Function();
    for (i = 0; i < 0x40; ++i) CHECK(g_object[i] == (unsigned char)(i * 7 + 1));
    printf(g_fails ? "0098e1b0_TEST FAIL\n" : "OK_0098e1b0\n");
    return g_fails ? 1 : 0;
}
