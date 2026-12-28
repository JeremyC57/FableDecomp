// Behaviour test for 0x009EED20, _M_find of the tree of map<CCharString, CCountedPointer<CConsoleInputBase> >. It links the row's object.
// A key that is there gives its node, the first one of equal keys; every other key gives the header. The tree does not change.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Find@12=??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@1@ABVCCharString@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Node { long Colour; Node *Parent, *Left, *Right; Data* Key; void* Object; void* Count; };
struct Tree { Node* Header; unsigned long Size; unsigned long Compare; };
extern "C" Node* __fastcall Find(const Tree* tree, int, Data* const* key);

static const char* names[7] = { 0, "addgold", "god", "god", "listall", "listalls", "zoom" };   // in order; the first key is a string without data
static const int parents[7] = { 1, 3, 1, -1, 5, 3, 5 };

static bool Run(int n, const char* text, int wanted)   // wanted: the number of the node, -1 = the header
{
    Data keys[7]; Node nodes[7], header, sameNodes[7], sameHeader; Tree tree, same; Data data = { text, 0 }; Data* key = text ? &data : 0;
    std::memset(&header, 0, sizeof header); std::memset(nodes, 0, sizeof nodes); std::memset(&tree, 0xCD, sizeof tree);
    header.Left = header.Right = &header; header.Key = (Data*)0x44444444;
    for (int i = 0; i < 7; ++i) { keys[i].Chars = names[i]; keys[i].Length = 0; nodes[i].Key = names[i] ? &keys[i] : 0; nodes[i].Object = &keys[i]; }
    if (n == 7) {
        for (int i = 0; i < 7; ++i) { Node* p = parents[i] < 0 ? &header : &nodes[parents[i]]; nodes[i].Parent = p; if (p == &header) continue; if (i < parents[i]) p->Left = &nodes[i]; else p->Right = &nodes[i]; }
        header.Parent = &nodes[3]; header.Left = &nodes[0]; header.Right = &nodes[6];
    } else if (n == 1) { nodes[2].Parent = &header; header.Parent = header.Left = header.Right = &nodes[2]; }
    tree.Header = &header; tree.Size = n; same = tree; sameHeader = header; std::memcpy(sameNodes, nodes, sizeof nodes);
    Node* found = Find(&tree, 0, &key);
    if (found != (wanted < 0 ? &header : &nodes[wanted])) return false;
    if (wanted >= 0 && Find(&tree, 0, &nodes[wanted].Key) != found) return false;   // the key itself, not only an equal text
    return !std::memcmp(&tree, &same, sizeof tree) && !std::memcmp(&header, &sameHeader, sizeof header) && !std::memcmp(nodes, sameNodes, sizeof nodes);
}

int main()
{
    bool ok = Run(0, "god", -1) && Run(0, 0, -1) && Run(1, "god", 2) && Run(1, "a", -1) && Run(1, "zz", -1) && Run(1, 0, -1)
           && Run(7, 0, 0) && Run(7, "addgold", 1) && Run(7, "god", 2) && Run(7, "listall", 4) && Run(7, "listalls", 5) && Run(7, "zoom", 6)
           && Run(7, "", -1) && Run(7, "addgol", -1) && Run(7, "God", -1) && Run(7, "gods", -1) && Run(7, "listallt", -1) && Run(7, "zooms", -1);
    std::printf(ok ? "009eed20_TEST PASS\n" : "009eed20_TEST FAIL\n");
    return ok ? 0 : 1;
}
