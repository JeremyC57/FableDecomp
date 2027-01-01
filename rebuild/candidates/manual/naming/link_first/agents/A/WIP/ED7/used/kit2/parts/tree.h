// STLport 4.6 tree: node {red / black, parent, left, right, value at +0x10}, tree {header, count}. The stand-in of _Rebalance only colours: the order is what counts here.
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; }; struct Tree { Node* Header; unsigned int Count; int Compare; };
static int g_rebalanced; extern "C" void __cdecl Rebalance(Node* x, Node*& root) { ++g_rebalanced; x->Black = false; root->Black = true; }
//A 0042971d _Rebalance
static Node* NextOf(Node* x) { if (x->Right) { x = x->Right; while (x->Left) x = x->Left; return x; } Node* y = x->Parent; while (x == y->Right) { x = y; y = y->Parent; } return x->Right != y ? y : x; }
static void EmptyTree(Tree* t, Node* header) { memset(header, 0, 0x10); header->Left = header->Right = header; t->Header = header; t->Count = 0; t->Compare = 0x77; }
