// Behaviour test for 0x00CD2D61: _Rb_tree<int, pair<const int, CCharString> >::_Rb_tree(const less<int>&, const allocator&)
// An empty tree: a header without a parent whose left and right are the header itself, its colour red, and no nodes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
static void Dirty() { void* p[8]; int i; for (i = 0; i < 8; ++i) { p[i] = malloc(0x18); memset(p[i], 0xAB, 0x18); } for (i = 0; i < 8; ++i) free(p[i]); }            // so that the new header is hardly zero by itself
extern "C" void* __fastcall Function(void* self, void* edx, const void* less, const void* allocator);
#pragma comment(linker, "/alternatename:@Function@16=??0?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHVCCharString@@@std@@@1@@Z")
int main()
{
    Dirty(); At<long>(g_self, 4) = 9; char a, b; CHECK(Function(g_self, 0, &a, &b) == g_self); void* h = At<void*>(g_self, 0); CHECK(h != 0 && _msize(h) == 0x18); CHECK(At<long>(g_self, 4) == 0); CHECK(At<char>(h, 0) == 0 && At<void*>(h, 4) == 0 && At<void*>(h, 8) == h && At<void*>(h, 12) == h);
    printf(g_fails ? "00cd2d61_TEST FAIL\n" : "LISTINIT_00cd2d61_PASS\n");
    return g_fails ? 1 : 0;
}
