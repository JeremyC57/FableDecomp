// Behaviour test for 0x0051DFF0: CThingManager::RemoveFromGameObjectList(CThingGameObject&) -- does nothing
// Many calls: the object and the argument stay as they were and the stack stays level (a call that left bytes on it would run out of stack).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* argument);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveFromGameObjectList@CThingManager@@QAEXAAVCThingGameObject@@@Z")
static unsigned char g_object[0x40], g_argument[0x40];
int main()
{
    char* const level = Here();
    int i; for (i = 0; i < 0x40; ++i) g_object[i] = g_argument[i] = (unsigned char)(i * 7 + 1);
    for (i = 0; i < 1000000; ++i) Function(g_object, 0, g_argument);
    for (i = 0; i < 0x40; ++i) CHECK(g_object[i] == (unsigned char)(i * 7 + 1) && g_argument[i] == g_object[i]);
    CHECK(Here() == level);
    printf(g_fails ? "0051dff0_TEST FAIL\n" : "OK_0051dff0\n");
    return g_fails ? 1 : 0;
}
