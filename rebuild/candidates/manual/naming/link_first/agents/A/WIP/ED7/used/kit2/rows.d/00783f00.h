//T _Rb_tree<unsigned __int64, pair<const unsigned __int64, CIntelligentPointer<CThing> > >::_M_insert: the node holds a pointer of its own that the thing counts
//P heap pointer tree
typedef unsigned __int64 Key; struct Value { Key K; Pointer P; }; struct Item : Node { Value V; };
extern "C" Node** __fastcall Function(Tree* self, void*, Node** result, Node* x, Node* y, const Value* value, Node* w);
//OWN 28
int main()
{
    for (int turn = 0; turn < 500; ++turn) {
        Tree t; Node header; int n = Random(20), i, count[8] = { 0 }; Key have[20]; Fresh(); EmptyTree(&t, &header); FreshHeap(); g_rebalanced = 0;
        for (i = 0; i < n; ++i) {
            Value v; v.K = ((Key)Random(3) << 32) + Random(50); int k = Random(6) - 1; Node *y = &header, *x = header.Parent; bool left = true, twice = false;
            for (int q = 0; q < i; ++q) twice = twice || have[q] == v.K;
            if (twice) { --i; --n; continue; }
            while (x) { y = x; left = v.K < ((Item*)x)->V.K; x = left ? x->Left : x->Right; }
            Make(&v.P, k); Node* made = 0; CHECK(Function(&t, 0, &made, 0, y, &v, left ? 0 : y) == &made); Item* z = (Item*)made; CHECK(z != 0 && SizeOf(z) == 0x20 && EndIsClean(z)); if (!z) break;
            CHECK(z->V.K == v.K && Holds(&z->V.P, k) && z->Parent == y && !z->Left && !z->Right && t.Count == (unsigned)i + 1 && g_rebalanced == i + 1); have[i] = v.K;
            if (k >= 0) { ++count[k]; CHECK(g_controls[k].Count == count[k] + 1); } Destroy(&v.P); CHECK(k < 0 || g_controls[k].Count == count[k]);
        }
        if (n) { Item* x = (Item*)header.Left; Key last = 0; for (i = 0; i < n; ++i) { CHECK(!i || x->V.K > last); last = x->V.K; if (i == n - 1) CHECK(x == header.Right); else x = (Item*)NextOf(x); } }
        while (header.Parent) { Node* x = header.Parent; while (x->Left || x->Right) x = x->Left ? x->Left : x->Right; if (x->Parent == &header) header.Parent = 0; else if (x->Parent->Left == x) x->Parent->Left = 0; else x->Parent->Right = 0; Destroy(&((Item*)x)->V.P); free(x); }
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0); HeapIsEmpty();
    }
