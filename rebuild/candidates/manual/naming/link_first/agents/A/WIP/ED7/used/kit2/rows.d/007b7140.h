//T std::copy_if over the markers of a list: the crate stacks of one type go to the end of the vector, every one a pointer of its own that the thing counts; the vector grows
//P heap pointer string
struct Base { void** Table; char Rest[0x18]; void* Manager; int Index; }; struct Thing { char Head[0x20]; unsigned int Parts[9]; Vec Map; char Rest[0x20]; Base* Def; }; struct Entry { int Kind; void* Part; }; struct Link { Link *Next, *Previous; Pointer Value; }; struct Stack { void** Table; int Count; char Rest[0x20]; int Type; };
static char g_manager[4]; static Stack g_stacks[4]; static int g_asked; extern "C" void __fastcall Deleted(void*) { CHECK(!"a definition that the manager holds was deleted"); }
extern "C" const int* __fastcall IndexOf(Base* base, void*, const Str* name) { CHECK(!strcmp(name->Text, "CCrateStackDef")); return &base->Index; }
extern "C" Stack** __fastcall DefOf(void* manager, void*, Stack** result, int index) { CHECK(manager == g_manager && index >= 0 && index < 4); ++g_asked; *result = &g_stacks[index]; ++g_stacks[index].Count; return result; }
//A 009ada10 DefOf 16
extern "C" void** __fastcall Function(void** result, void*, Link* first, Link* last, Vec* to, int type); extern "C" void __fastcall Grow(Vec* self, void*, Pointer* place, const Pointer* x, const void* tag, unsigned int n, bool end);
//OWN 24
//X 007b6ef0 Grow 28
static Thing g_things[8]; static int Length(const Vec* v) { return (v->Last - v->First) / 8; }
static bool Counts(const int* key, int n, const int* more) { int c[8] = { 0 }, i; for (i = 0; i < n; ++i) if (key[i] >= 0) ++c[key[i]]; for (i = 0; i < 8; ++i) if (g_controls[i].Count != c[i] + more[i]) return false; return true; }
static void Drop(Vec* v) { for (Pointer* p = (Pointer*)v->First; p != (Pointer*)v->Last; ++p) Destroy(p); free(v->First); }
int main()
{
    CHECK(sizeof(Thing) == 0x74 && sizeof(Stack) == 0x2C); static void *base_table[15], *stack_table[2]; base_table[14] = (void*)IndexOf; stack_table[1] = (void*)Deleted; static Base bases[8]; static Link links[24], head; Entry map[2]; int turn, i;
    for (turn = 0; turn < 2000; ++turn) {
        Fresh(); FreshHeap(); g_strings = g_asked = 0; for (i = 0; i < 4; ++i) { g_stacks[i].Table = stack_table; g_stacks[i].Count = 1; g_stacks[i].Type = Random(3); } map[0].Kind = 5; map[1].Kind = 0xB5;
        for (i = 0; i < 8; ++i) { bases[i].Table = base_table; bases[i].Manager = g_manager; bases[i].Index = Random(4); memset(&g_things[i], 0, sizeof(Thing)); g_things[i].Def = &bases[i]; g_things[i].Map.First = (char*)map; g_things[i].Map.Last = (char*)(map + 2); if (Random(4)) g_things[i].Parts[5] = 0x200000; else g_things[i].Parts[5] = ~0x200000u; g_controls[i].Item = &g_things[i]; }
        int n = Random(25), type = Random(3), key[40], m = Random(4), room = m + Random(4), more[8] = { 0 }, stacks = 0; Vec v; v.First = room ? (char*)malloc(8 * room) : 0; v.Last = v.First + 8 * m; v.End = v.First + 8 * room; for (i = 0; i < m; ++i) Make((Pointer*)v.First + i, key[i] = Random(8));
        head.Next = head.Previous = &head; for (i = 0; i < n; ++i) { int k = Random(8); Make(&links[i].Value, k); ++more[k]; links[i].Next = &head; links[i].Previous = head.Previous; head.Previous->Next = &links[i]; head.Previous = &links[i]; if (g_things[k].Parts[5] & 0x200000) { ++stacks; if (g_stacks[bases[k].Index].Type == type) key[m++] = k; } }
        void* result = 0; CHECK(Function(&result, 0, head.Next, &head, &v, type) == &result && result == &v); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs == g_frees + (v.First != 0) && g_asked == stacks && g_strings == 0); CHECK(Counts(key, m, more)); for (i = 0; i < 4; ++i) CHECK(g_stacks[i].Count == 1); if (g_fails) return 1;
        for (i = 0; i < m; ++i) CHECK(Holds((Pointer*)v.First + i, key[i]) && ((Pointer*)v.First)[i].Table != (void**)0x5B5B5B5B); Drop(&v); CHECK(Counts(key, 0, more)); HeapIsEmpty();
    }
    static const int none[8] = { 0 };
    for (turn = 0; turn < 3000; ++turn) {        // the growth by itself: n pointers at any place
        int size = Random(9), at = Random(size + 1), n = Random(5), key[16], len = size + (size > n ? size : n), k = Random(9) - 1; bool end = at == size && Random(2); Fresh(); FreshHeap(); Pointer *c = size || Random(2) ? (Pointer*)malloc(8 * size + 8) : 0, other; for (i = 0; i < size; ++i) Make(&c[i], key[i] = Random(9) - 1);
        const Pointer* x = &other; if (size && Random(3) == 0) { int q = Random(size); x = c + q; k = key[q]; } Make(&other, k); int before = g_frees; int more[8] = { 0 }; if (k >= 0) more[k] = 1; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; Grow(&v, 0, c + at, x, 0, n, end);
        Pointer* d = (Pointer*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n; CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 8 * (unsigned)len && (!d || EndIsClean(d)) && Counts(key, size, more)); if (g_fails) return 1;
        for (i = 0; i < size; ++i) CHECK(Holds(&d[i], key[i])); Drop(&v); CHECK(Counts(key, 0, more)); HeapIsEmpty();
    }
    Pointer x; Fresh(); FreshHeap(); Make(&x, 2); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8 && g_controls[2].Count == 1); CHECK(none[0] == 0); HeapIsEmpty();        // no memory: nothing is written to address 0, nothing counted
