//T CTCDExperienceOrb::GetExperienceOrbsToCreateForTotalExperience: each orb takes the greatest size below the rest (the smallest size if none is, one at least), the list grows
//P heap grow4
struct Node { bool Black; Node *Parent, *Left, *Right; int Key; float Scale; };
static Node* Build(Node* n, int from, int to, Node* parent) { if (from >= to) return 0; int m = (from + to) / 2; n[m].Parent = parent; n[m].Left = Build(n, from, m, &n[m]); n[m].Right = Build(n, m + 1, to, &n[m]); n[m].Black = true; return &n[m]; }
extern "C" void __fastcall Function(const void* self, void*, int total, Vec* orbs);
//OWN 16
//X 00440990 Grow 28
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        Node n[8], head; char def[0x40], self[0x14]; int size = 1 + Random(7), i, key = Random(4) - 1, model[400], m = 0, total = Random(4) ? Random(300) : Random(7) - 3; if (total > 60 && key + 1 < 2) total = 60; memset(&head, 0, sizeof head);
        for (i = 0; i < size; ++i) { n[i].Key = key; key += 1 + Random(25); } head.Parent = Build(n, 0, size, &head); head.Left = &n[0]; head.Right = &n[size - 1]; At<Node*>(def, 0x2C) = &head; At<int>(def, 0x30) = size; At<void*>(self, 0xC) = def;
        FreshHeap(); Vec v = { 0, 0, 0 }; if (Random(2)) { v.First = (char*)malloc(8); v.Last = v.First + 4; v.End = v.First + 8; At<int>(v.First, 0) = model[m++] = 77; }
        for (int rest = total; rest > 0;) { for (i = 0; i < size && n[i].Key < rest; ++i) { } int orb = n[i ? i - 1 : 0].Key; if (orb < 1) orb = 1; model[m++] = orb; rest -= orb; }
        Function(self, 0, total, &v); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First)); CHECK(Length(&v) != m || !memcmp(model, v.First, 4 * m)); CHECK(g_mallocs == g_frees + (v.First != 0)); free(v.First); HeapIsEmpty();
    }
    GrowthTest();
