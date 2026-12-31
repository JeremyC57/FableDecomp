// Behaviour test for 0x00485A46 _Rb_tree<CWideString, pair<const CWideString,bool>>::_M_create_node: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@copy_wide@12")
#pragma comment(linker, "/alternatename:@row@12=?_M_create_node@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCWideString@@_N@std@@@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Node { long color; Node* parent; Node* left; Node* right; long key; unsigned char value; unsigned char pad[3]; };
struct Tree { Node* header; unsigned count; };
struct Pair { long key; unsigned char value; unsigned char pad[3]; };
static int g_bad;
static int g_copies; static const void* g_from;
extern "C" long* __fastcall copy_wide(long* t, void*, const long* from) { ++g_copies; g_from = from; *t = *from; return t; }
extern "C" Node* __fastcall row(void* t, void*, const Pair* v);

int main()
{
    for (int i = 0; i < 64; ++i) {
        ++g_case; Pair v; v.key = i * 7919; v.value = (unsigned char)(i & 1); Tree t = { (Node*)3, 9 }; g_copies = 0;
        Node* n = row(&t, 0, &v);
        CHECK(n && _msize(n) == 0x18 && g_copies == 1 && g_from == &v.key && n->key == v.key && n->value == v.value && t.header == (Node*)3 && t.count == 9);
        free(n);
    }
    puts("00485a46_TEST PASS");
    return 0;
}
