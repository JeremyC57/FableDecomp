// Behaviour test for 0x00CD2860: _Rb_tree_base<pair<const int, CCharString> >::_Rb_tree_base(const allocator&)
// The header is a new block of 0x18 bytes; the word beside it is not touched.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
extern "C" void* __fastcall Function(void* self, void* edx, const void* allocator);
#pragma comment(linker, "/alternatename:@Function@12=??0?$_Rb_tree_base@U?$pair@$$CBHVCCharString@@@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBHVCCharString@@@std@@@1@@Z")
int main()
{
    At<long>(g_self, 4) = 9; char a; CHECK(Function(g_self, 0, &a) == g_self); void* h = At<void*>(g_self, 0); CHECK(h != 0 && _msize(h) == 0x18); CHECK(At<long>(g_self, 4) == 9);
    printf(g_fails ? "00cd2860_TEST FAIL\n" : "ALLOC22_00cd2860_PASS\n");
    return g_fails ? 1 : 0;
}
