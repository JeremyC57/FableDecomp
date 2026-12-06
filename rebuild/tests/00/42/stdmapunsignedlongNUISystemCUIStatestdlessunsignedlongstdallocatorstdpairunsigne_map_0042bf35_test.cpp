// Host model of 0x0042BF35 std::map<unsigned long, NUISystem::CUIState>::map() (STLport 4.6 _map.h): construct the tree from a
// default comparator and allocator temporary (_Rb_tree(comp, alloc) 0x0042B72B): an empty tree whose header links to itself.
#include <cstdio>
#include <cstdlib>
struct Less { }; struct Alloc { };
struct Node { bool color; Node* parent; Node* left; Node* right; };
struct Tree {
    Node* header; unsigned long count;
    Tree(const Less&, const Alloc&) { header = (Node*)std::malloc(0x38); header->color = false; header->parent = 0; header->left = header; header->right = header; count = 0; }
    ~Tree() { std::free(header); }
};
struct Map { Tree t; Map() : t(Less(), Alloc()) { } };
int main() {
    Map m;
    bool ok = m.t.count == 0 && m.t.header && m.t.header->parent == 0 && m.t.header->left == m.t.header && m.t.header->right == m.t.header;
    std::printf(ok ? "0042bf35_TEST PASS\n" : "0042bf35_TEST FAIL\n");
    return ok ? 0 : 1;
}
