// Behaviour test for 0x009F9A50 std::map<long, CCharString>::clear(): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCCharString@@@std@@@2@@Z=@erase@12")
#pragma comment(linker, "/alternatename:@row@8=?clear@?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@QAEXXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Node { unsigned char colour; unsigned char pad[3]; Node* parent; Node* left; Node* right; }; struct Map { Node* header; unsigned count; unsigned after; };
static Map g_map; static Node g_header, g_n[3]; static int g_erased, g_bad;
extern "C" void __fastcall erase(void* t, void*, Node* x) { ++g_erased; if (t != &g_map || x != &g_n[0] || g_header.parent != &g_n[0] || g_header.left != &g_n[1] || g_header.right != &g_n[2] || !g_map.count) ++g_bad; }   // the root goes in before the header is reset
extern "C" void __fastcall row(void* t, void*);

int main()
{
    static const unsigned counts[] = { 0, 1, 2, 77, 0x80000000 };
    for (int c = 0; c < 5; ++c) {
        ++g_case; g_map.header = &g_header; g_map.count = counts[c]; g_map.after = 0x5a5a5a5a; memset(g_n, 0x33, sizeof g_n); g_header.colour = 7; g_header.parent = &g_n[0]; g_header.left = &g_n[1]; g_header.right = &g_n[2]; g_erased = g_bad = 0;
        Node kept = g_header; row(&g_map, 0); CHECK(g_map.header == &g_header && g_map.count == 0 && g_map.after == 0x5a5a5a5a && g_bad == 0 && g_header.colour == 7);
        if (!counts[c]) { CHECK(g_erased == 0 && memcmp(&kept, &g_header, sizeof kept) == 0); } else { CHECK(g_erased == 1 && g_header.parent == 0 && g_header.left == &g_header && g_header.right == &g_header); }
    }
    puts("CTCCARRYABLE_ONKILL_009F9A50_TEST PASS");
    return 0;
}
