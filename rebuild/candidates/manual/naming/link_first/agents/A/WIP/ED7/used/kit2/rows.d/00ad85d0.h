//T vector<QuadricOptimiserInternals::COptimisedVertex>::_M_fill_insert: a vertex that moves or is written keeps its three trees for itself; without room the growth function gets the call
//P heap owner
struct Vertex { int Plain[0x21]; Vec Faces; bool Exists; int Unique, Output; Vec Groups, Pairs; int End; };      // 0xB8 bytes, trees at +0x84, +0x9C, +0xA8; +0x24 and the last four bytes are gaps
static void Make(Vertex* v, int k) { for (int i = 0; i < 0x21; ++i) ((float*)v->Plain)[i] = (float)(k + i); Fill(&v->Faces, k); v->Exists = (k & 1) != 0; v->Unique = k + 50; v->Output = k + 51; Fill(&v->Groups, k ? k + 4 : 0); Fill(&v->Pairs, k ? k + 8 : 0); }
static bool Is(const Vertex* v, int k) { for (int i = 0; i < 0x21; ++i) if (i != 9 && ((float*)v->Plain)[i] != (float)(k + i)) return false; return ValueOf(&v->Faces) == k && v->Exists == ((k & 1) != 0) && v->Unique == k + 50 && v->Output == k + 51 && ValueOf(&v->Groups) == (k ? k + 4 : 0) && ValueOf(&v->Pairs) == (k ? k + 8 : 0); }
extern "C" void* __fastcall VertexCopy(Vertex* v, void*, const Vertex* x) { Make(v, x->Unique - 50); return v; }
extern "C" void __fastcall VertexEnd(Vertex* v) { OwnerEnd(&v->Faces); OwnerEnd(&v->Groups); OwnerEnd(&v->Pairs); }
//A 00ad77f0 VertexCopy 12
//A 00ad7400 VertexEnd 4
//A 00ad3720 OwnerSet 12
//A 00ad3e30 OwnerSet 12
//A 00ad6140 OwnerSet 12
static int g_grown; static Vec* g_self; static Vertex* g_place; static const Vertex* g_value; static unsigned int g_number;
extern "C" void __fastcall Grow(Vec* self, void*, Vertex* place, const Vertex* x, const void*, unsigned int n, bool end) { ++g_grown; CHECK(self == g_self && place == g_place && x == g_value && n == g_number && !end); }
//A 00ad81f0 Grow 28
extern "C" void __fastcall Function(Vec* self, void*, Vertex* place, unsigned int n, const Vertex* x);
//OWN 20
int main()
{
    CHECK(sizeof(Vertex) == 0xB8);
    for (int turn = 0; turn < 3000; ++turn) {
        static Vertex c[12]; int size = Random(8), room = size + Random(5), at = Random(size + 1), n = Random(5), key[20], i; FreshHeap(); g_owners = 0; memset(c, 0x5B, sizeof c);
        for (i = 0; i < size; ++i) Make(&c[i], key[i] = Some());
        Vertex other; int k = Some(); Make(&other, k); const Vertex* x = &other; if (size && Random(3) == 0) { int s = Random(size); x = &c[s]; k = key[s]; }      // the value may be an element
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; g_self = &v; g_place = c + at; g_value = x; g_number = n; g_grown = 0;
        Function(&v, 0, c + at, n, x); CHECK(g_grown == (n && size + n > room)); CHECK(v.First == (char*)c && v.End == (char*)(c + room));
        if (!g_grown) { for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n; }
        CHECK(v.Last == (char*)(c + size) && g_owners == 3 * size + 3 && c[size].Plain[0] == 0x5B5B5B5B);
        for (i = 0; i < size; ++i) CHECK(Is(&c[i], key[i]));
        for (i = 0; i < size; ++i) { VertexEnd(&c[i]); for (int q = i + 1; q < size; ++q) CHECK(Is(&c[q], key[q])); } VertexEnd(&other); HeapIsEmpty();
    }
