// map<K, V>::operator[] over four-byte keys and values, and the tree's insert_unique with a place to try first
typedef Node* const* Place; static int KeyOf(const Node* n) { return At<int>(n, 0x10); } static bool Less(int a, int b); static int g_want;
extern "C" int* __fastcall Function(Tree* self, void*, const int* key); extern "C" Node** __fastcall InsertAt(Tree* self, void*, Node** result, Node* place, const int* pair);
static void CheckTree(const Tree* t, const int* keys, int n)        // in order, ends and parents right, every node a block of its own
{
    CHECK((int)t->Count == n && t->Compare == 0x77); int q = 0; const Node* h = t->Header; if (!n) { CHECK(!h->Parent && h->Left == h && h->Right == h); return; } CHECK(h->Parent && h->Parent->Parent == h);
    for (Node* x = h->Left; x != h && q < 60; x = NextOf(x), ++q) { CHECK(SizeOf(x) == 0x18 && EndIsClean(x) && KeyOf(x) == keys[q] && (!x->Left || x->Left->Parent == x) && (!x->Right || x->Right->Parent == x)); if (q == n - 1) CHECK(h->Right == x); } CHECK(q == n);
}
static int Put(int* keys, int n, int k) { int i = 0; while (i < n && Less(keys[i], k)) ++i; if (i < n && keys[i] == k) return -1; for (int j = n; j > i; --j) keys[j] = keys[j - 1]; keys[i] = k; return i; }
static void Drop(Node* x) { if (x) { Drop(x->Left); Drop(x->Right); free(x); } }
static Node* Nth(const Tree* t, int i) { Node* x = t->Header->Left; while (i--) x = NextOf(x); return x; }
static void MapTest(bool zero)
{
    for (int turn = 0; turn < 1500; ++turn) {
        Tree t; Node header; int keys[40], n = 0, i; EmptyTree(&t, &header); FreshHeap(); g_rebalanced = 0; int range = 1 + Random(60);
        for (i = 0; i < 24; ++i) {
            int k = Random(2) ? Random(range) : -Random(range), pair[2] = { k, 1000 + i }, slot = Put(keys, n, k); n += slot >= 0;
            if (turn % 2) { int* p = Function(&t, 0, &k); Node* x = (Node*)((char*)p - 0x14); CHECK(KeyOf(x) == k); if (slot >= 0) { CHECK(SizeOf(x) == 0x18 && Nth(&t, slot) == x); if (zero) CHECK(*p == 0); *p = k * 3; } CHECK(*p == k * 3); }
            else { Node *result = 0, *place = n - (slot >= 0) ? Nth(&t, Random(n - (slot >= 0) + 1)) : t.Header; CHECK(InsertAt(&t, 0, &result, place, pair) == &result); CHECK(KeyOf(result) == k && (slot < 0 || SizeOf(result) == 0x18 && Nth(&t, slot) == result)); if (slot >= 0) { CHECK(At<int>(result, 0x14) == 1000 + i); At<int>(result, 0x14) = k * 3; } else CHECK(At<int>(result, 0x14) == k * 3); }
            CHECK(g_rebalanced == n && g_mallocs == n); CheckTree(&t, keys, n); if (g_fails) return;        // a tree that is wrong is not walked again
        }
        Drop(header.Parent); HeapIsEmpty();
    }
}
