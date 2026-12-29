// Behaviour test for 0x00CD365E: map<int, CCharString>::map()
// An empty map: a header without a parent whose left and right are the header itself, its colour red, and no nodes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@QAE@XZ")
int main()
{
    At<long>(g_self, 4) = 9; CHECK(Function(g_self) == g_self); void* h = At<void*>(g_self, 0); CHECK(h != 0 && _msize(h) == 0x18); CHECK(At<long>(g_self, 4) == 0); CHECK(At<char>(h, 0) == 0 && At<void*>(h, 4) == 0 && At<void*>(h, 8) == h && At<void*>(h, 12) == h); CHECK(At<long>(g_self, 8) == 0);
    printf(g_fails ? "00cd365e_TEST FAIL\n" : "00cd365e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
