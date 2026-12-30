// Behaviour test for 0x005BACEC, _M_lower_bound of map<EClothingSuitPart, bool>, linked with the row's object: the first node whose key is not less, else the header.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
struct Node { Node* Colour; Node* Parent; Node* Left; Node* Right; int Key; };
struct Tree { Node* Header; unsigned long Count; };
extern "C" Node* __fastcall LowerBound(const Tree* tree, int, const int* key);
#pragma comment(linker, "/alternatename:@LowerBound@12=?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z")
static Node* Find(const Tree& t, int key) { return LowerBound(&t, 0, &key); }

int main()
{
    Node header, n[5]; Tree tree = { &header, 0 }; int i;
    memset(&header, 0, sizeof header); memset(n, 0, sizeof n); header.Left = header.Right = &header; header.Key = 7;
    CHECK(Find(tree, 7) == &header && Find(tree, -9) == &header);         // an empty tree
    for (i = 0; i < 5; ++i) n[i].Key = 10 * i - 20;                       // -20 -10 0 10 20
    header.Parent = &n[2]; n[2].Left = &n[0]; n[0].Right = &n[1]; n[2].Right = &n[4]; n[4].Left = &n[3]; tree.Count = 5;
    for (i = -25; i <= 25; ++i) {                                         // signed keys; equal keys count
        int k; for (k = 0; k < 5 && n[k].Key < i; ++k) {}
        CHECK(Find(tree, i) == (k < 5 ? &n[k] : &header));
    }
    puts("OK_0x005bacec");
    return 0;
}
