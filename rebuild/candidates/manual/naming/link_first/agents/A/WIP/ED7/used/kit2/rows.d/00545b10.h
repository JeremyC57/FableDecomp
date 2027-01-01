//T NUISystem::CSpellContainer::UnAssignSpell: a new spell in the slot is marked for deletion and the base spell takes its place; else the slot's child is marked and a new empty one takes over its places and colours; the list inside a deletion is copied
//P heap tree
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Component { void** Table; Tree States; int Marked, Id; }; struct Holder { Component* Object; Info* Count; }; struct Link { Link *Next, *Previous; void* Value; }; struct Deletion { int Method; Link* List; };
struct State { char Head[8]; float X, Y; char Middle[8]; unsigned int Colour; char Rest[8]; }; struct StateNode : Node { unsigned long Key; State Value; };
static char g_self[0x174]; static Component *g_made; static int g_madeCount, g_added, g_slot, g_keep, g_gone; static Component* g_child; static Holder g_kept; static StateNode g_other;
extern "C" void __fastcall SetDeletion(Component* c, void*, int method, Link* list) { CHECK(method == 1 && SizeOf(list) == 12 && list->Next == list && list->Previous == list); free(list); ++c->Marked; }        // the argument is the callee's to end
extern "C" Tree* __fastcall GetStates(Component* c) { return &c->States; }
extern "C" void* __fastcall EndComponent(Component* c, void*, int flags) { CHECK(flags == 1); ++g_gone; return c; }
static void* g_table[83]; static StateNode* Find(Tree* t, unsigned long key) { Node* x = t->Header->Parent; while (x && ((StateNode*)x)->Key != key) x = ((StateNode*)x)->Key < key ? x->Right : x->Left; return (StateNode*)x; }
extern "C" State* __fastcall StateOf(Tree* t, void*, const unsigned long* key) { StateNode* n = Find(t, *key); if (n) return &n->Value; g_other.Value.X = -1; g_other.Value.Y = -2; g_other.Value.Colour = 3; return &g_other.Value; }        // a state that the child lacks: a new one
//A 0042d5b1 StateOf 12
static char g_manager[4]; extern "C" void* __fastcall Manager() { return g_manager; } extern "C" Component* __fastcall CreateComponent(void* manager, void*, int def) { CHECK(manager == g_manager && def == 77); ++g_madeCount; return g_made; }
//A 0041e5f2 Manager 0
//A 0041d21b CreateComponent 12
extern "C" void __fastcall AddChild(void* self, void*, const Holder* child, unsigned long slot) { CHECK(self == g_self); ++g_added; g_slot = slot; g_child = child->Object; if (g_keep) { g_kept = *child; if (g_kept.Count) ++g_kept.Count->Count; } }
extern "C" void __fastcall Function(void* self, void*, unsigned long slot);
//OWN 12
extern "C" void __fastcall Dispatch(Link** list, void*, Link* place, Link* first, Link* last, const void* tag);
//X 0042b4c3 Dispatch 24
struct Body { Component C; Node Header; StateNode Nodes[6]; };
static Node* Build(StateNode* n, int from, int to, Node* parent) { if (from >= to) return 0; int m = (from + to) / 2; n[m].Parent = parent; n[m].Left = Build(n, from, m, &n[m]); n[m].Right = Build(n, m + 1, to, &n[m]); n[m].Black = true; return &n[m]; }
static void Fill(Body* b, int states) { memset(b, 0, sizeof *b); b->C.Table = g_table; EmptyTree(&b->C.States, &b->Header); unsigned long key = 0; for (int i = 0; i < states; ++i) { b->Nodes[i].Key = key += 1 + Random(3); b->Nodes[i].Value.X = (float)Random(1000); b->Nodes[i].Value.Y = (float)Random(1000); b->Nodes[i].Value.Colour = Random(100000); memset(b->Nodes[i].Value.Rest, 0x31, 8); } if (states) { b->Header.Parent = Build(b->Nodes, 0, states, &b->Header); b->Header.Left = &b->Nodes[0]; b->Header.Right = &b->Nodes[states - 1]; } b->C.States.Count = states; }
static int g_oldEnded; extern "C" void __fastcall OldEnd(void*) { ++g_oldEnded; }
int main()
{
    static void* self_table[143]; self_table[142] = (void*)AddChild; g_table[0] = (void*)EndComponent; g_table[62] = (void*)SetDeletion; g_table[82] = (void*)GetStates; CHECK(sizeof(State) == 0x24); static Body child, made, spell;
    for (int turn = 0; turn < 1500; ++turn) {
        memset(g_self, 0, sizeof g_self); At<void*>(g_self, 0) = self_table; Holder children[4], bases[4]; memset(children, 0x77, sizeof children); int slot = Random(4), i, where = Random(3); FreshHeap(); g_madeCount = g_added = g_gone = g_oldEnded = 0; g_keep = Random(2);
        Fill(&child, Random(7)); Fill(&made, Random(7)); Fill(&spell, 0); Body before = made; g_made = &made.C; children[slot].Object = &child.C; Info* old[4]; for (i = 0; i < 4; ++i) { old[i] = Random(4) ? (Info*)malloc(12) : 0; bases[i].Object = old[i] ? &spell.C : 0; bases[i].Count = old[i]; if (old[i]) { old[i]->Count = 1 + Random(2); old[i]->Delete = OldEnd; old[i]->Object = &spell.C; } }
        At<void*>(g_self, 0xB0) = children; At<void*>(g_self, 0x15C) = bases; At<void*>(g_self, 0x168) = where ? &spell.C : 0; At<int>(g_self, 0x16C) = where == 1 ? slot : (slot + 1) % 4; At<int>(g_self, 0x170) = 77; int held = old[slot] ? old[slot]->Count : 0;
        Function(g_self, 0, slot); CHECK(g_added == 1 && g_slot == slot && g_gone == 0);
        if (where == 1) { CHECK(spell.C.Marked == 1 && child.C.Marked == 0 && g_madeCount == 0 && At<int>(g_self, 0x168) == 0 && g_child == bases[slot].Object && bases[slot].Count == old[slot]); CHECK(!old[slot] || old[slot]->Count == held + g_keep); if (g_keep && old[slot]) --old[slot]->Count; }
        else { CHECK(child.C.Marked == 1 && spell.C.Marked == 0 && g_madeCount == 1 && g_child == &made.C && bases[slot].Object == &made.C && At<void*>(g_self, 0x168) == (where ? &spell.C : 0)); Info* n = bases[slot].Count; CHECK(SizeOf(n) == 12 && n->Count == 1 + g_keep && n->Object == &made.C); CHECK(g_oldEnded == (held == 1)); CHECK(!held || (held == 1 ? SizeOf(old[slot]) == 0 : old[slot]->Count == held - 1)); if (held == 1) old[slot] = 0;
            for (i = 0; i < (int)made.C.States.Count; ++i) { StateNode *a = &made.Nodes[i], *f = Find(&child.C.States, a->Key); CHECK(a->Value.X == (f ? f->Value.X : -1) && a->Value.Y == (f ? f->Value.Y : -2) && a->Value.Colour == (f ? f->Value.Colour : 3) && !memcmp(a->Value.Rest, before.Nodes[i].Value.Rest, 8) && !memcmp(a->Value.Middle, before.Nodes[i].Value.Middle, 8)); } n->Delete(n->Object); CHECK(g_gone == 1); free(n); }
        for (i = 0; i < 4; ++i) free(old[i]); HeapIsEmpty();
    }
    for (int turn = 0; turn < 600; ++turn) {        // the copying of a deletion's list: the components go before the place in their order
        FreshHeap(); Link a = { &a, &a, 0 }, *from = &a, to = { &to, &to, 0 }, *list = &to, *place = &to; int n = Random(6), m = Random(5), at = Random(m + 1), i; for (i = 0; i < n + m; ++i) { Link* x = (Link*)malloc(12); Link* h = i < n ? from : &to; x->Value = (void*)(1000 + i); x->Next = h; x->Previous = h->Previous; h->Previous->Next = x; h->Previous = x; }
        place = to.Next; for (i = 0; i < at; ++i) place = place->Next; Dispatch(&list, 0, place, from->Next, from, 0); Link* x = to.Next; for (i = 0; i < n + m; ++i, x = x->Next) { int want = i < at ? 1000 + n + i : i < at + n ? 1000 + i - at : 1000 + i; CHECK(x->Value == (void*)want); CHECK(SizeOf(x) == 12); CHECK(EndIsClean(x)); CHECK(x->Previous->Next == x); if (SizeOf(x) != 12) return 1; } CHECK(x == &to && g_mallocs == 2 * n + m);
        for (i = 0, x = from->Next; x != from; x = x->Next, ++i) CHECK(x->Value == (void*)(1000 + i)); CHECK(i == n); Link* heads[2] = { from, &to }; for (i = 0; i < 2; ++i) for (x = heads[i]->Next; x != heads[i];) { Link* q = x->Next; free(x); x = q; } HeapIsEmpty();
    }
