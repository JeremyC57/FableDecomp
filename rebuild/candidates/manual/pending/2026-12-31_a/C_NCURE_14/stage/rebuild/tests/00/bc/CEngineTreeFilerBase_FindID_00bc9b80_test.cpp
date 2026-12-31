// Links the row's object: CEngineTreeFilerBase::FindID(key). A tree over keys of three words: a branch takes a few bits of one word (which word, shift, width) for the next node, a leaf holds the whole key.
// The leaf's address comes back when all words of its key are the asked ones, else 0.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { unsigned char Leaf, Word, Shift, Bits; unsigned long Rest[6]; void* Link[8]; };          // the links of a branch, the key of a leaf from +0x1C on
struct Filer { Node* Root; long KeySize; unsigned long Rest[2]; };
extern "C" void* __fastcall Row(const Filer* self, int, const unsigned long* key);
#pragma comment(linker, "/alternatename:@Row@12=?FindID@CEngineTreeFilerBase@@QAEKPAK@Z")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Sizeof@CVertexBufferBase@@QBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?AddNewKey@CEngineTreeFilerBase@@AAEKPAK@Z=_Never")
#pragma comment(linker, "/alternatename:?IsBusy@CVertexBufferBase@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?BuildNewBuffer@CEngineVertexBufferPool@@QAEPAV?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@PAKW4EVertexType@@JJKW4EVertexBufferPool@@@Z=_Never")
static Node g_nodes[16]; static int g_count = 0;
static Node* Branch(int word, int shift, int bits) { Node* n = &g_nodes[g_count++]; std::memset(n, 0, sizeof(*n)); n->Word = (unsigned char)word; n->Shift = (unsigned char)shift; n->Bits = (unsigned char)bits; return n; }
static Node* Leaf(unsigned long a, unsigned long b, unsigned long c) { Node* n = &g_nodes[g_count++]; std::memset(n, 0, sizeof(*n)); n->Leaf = 1; n->Word = 2; n->Bits = 3; n->Link[0] = (void*)a; n->Link[1] = (void*)b; n->Link[2] = (void*)c; return n; }
int main()
{
    int size, i, k; Filer f = { 0, 3, { 0, 0 } };
    Node* root = Branch(1, 4, 2); Node* low = Branch(0, 29, 3); Node* deep = Branch(2, 0, 1); Node* leaves[6];
    leaves[0] = Leaf(0xE0000005, 0x00, 7); leaves[1] = Leaf(0x20000005, 0x40, 8); leaves[2] = Leaf(1, 0x15, 2); leaves[3] = Leaf(1, 0x15, 3); leaves[4] = Leaf(9, 0x3F, 9); leaves[5] = Leaf(4, 5, 6);
    root->Link[0] = low; root->Link[1] = deep; root->Link[3] = leaves[4]; low->Link[7] = leaves[0]; low->Link[1] = leaves[1]; deep->Link[0] = leaves[2]; deep->Link[1] = leaves[3];
    for (size = 0; size <= 3; ++size) for (i = 0; i < 6; ++i) for (k = -1; k < 3; ++k) {
        unsigned long key[3]; f.Root = i == 5 ? leaves[5] : root; f.KeySize = size; std::memcpy(key, leaves[i]->Link, 12);                      // i == 5: the root is a leaf
        if (k >= 0) key[k] += k == 0 ? 0x100 : k == 1 ? 0x1000 : 0x100;                                                                         // the same way down, one other word
        CHECK(Row(&f, 0, key) == (k < size ? (k < 0 ? (void*)leaves[i] : 0) : (void*)leaves[i]));
    }
    f.Root = root; f.KeySize = 3; { unsigned long none[3] = { 1, 0x25, 2 }, none2[3] = { 0, 0, 0 }; CHECK(Row(&f, 0, none) == 0 && Row(&f, 0, none2) == 0); }      // no node on the way
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bc9b80_TEST PASS\n");
    return 0;
}
