// Behaviour test for 0x00884660, std::map<CThing*, state of a screen filter>::~map(). It links the row's object.
// A tree with nodes gives its root to _M_erase (0x008834F0, here the test's own) and its head is emptied before it is freed; an empty tree gives nothing; a tree without a head is left alone.
#include <cstdio>
#include <cstdlib>

class CThing;
namespace NScreenEffect { class CScreenEffectPriorityStack { public: class CScreenFilterEntry { public: class CThingGraphicByPassFlagState { }; }; }; }
typedef NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState State;
struct Node { long Colour; Node *Parent, *Left, *Right; long Value[2]; };
namespace std {
template <class A, class B> struct pair;
template <class T> struct _Select1st; template <class T> struct less; template <class T> class allocator;
template <class T> struct _Rb_tree_node;
template <class K, class V, class KV, class C, class A> class _Rb_tree { public: Node* Head; unsigned long Size; private: void _M_erase(_Rb_tree_node<V>* root); };
template <class K, class V, class C = less<K>, class A = allocator<pair<K const, V> > > class map { public: ~map(); _Rb_tree<K, pair<K const, V>, _Select1st<pair<K const, V> >, C, A> Tree; };
}
typedef std::pair<CThing* const, State> Value;
typedef std::_Rb_tree<CThing*, Value, std::_Select1st<Value>, std::less<CThing*>, std::allocator<Value> > Tree;
typedef std::map<CThing*, State> Map;
static int g_erased; static void *g_root, *g_tree;
template <> void Tree::_M_erase(std::_Rb_tree_node<Value>* root) { ++g_erased; g_root = root; g_tree = this; }
#define CHECK(x) if (!(x)) { std::printf("00884660_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    for (int n = 0; n < 4; ++n) {
        static Node root, least, most; static long slot[4]; Tree* tree = (Tree*)slot; Map* map = (Map*)slot; slot[2] = slot[3] = 0x55;
        Node* head = (Node*)std::malloc(sizeof(Node)); head->Colour = 0; head->Parent = n ? &root : 0; head->Left = n ? &least : head; head->Right = n ? &most : head;
        tree->Head = head; tree->Size = n; g_erased = 0;
        map->~Map();
        CHECK(n ? g_erased == 1 && g_root == &root && g_tree == tree : g_erased == 0)
        CHECK(tree->Size == 0 && slot[2] == 0x55 && slot[3] == 0x55)
        tree->Head = 0; g_erased = 0;
        map->~Map();
        CHECK(g_erased == 0 && tree->Head == 0)
    }
    std::printf("00884660_TEST PASS\n");
    return 0;
}
