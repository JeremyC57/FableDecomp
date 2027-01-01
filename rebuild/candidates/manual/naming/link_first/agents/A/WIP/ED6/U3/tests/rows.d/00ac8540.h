//T COptimisedPrimitive::PaintSegments gives each group of connected triangles its number; PaintSegment walks from one triangle to its neighbours, first come first, and lists what it reached; the list of numbers is made and given back
//P heap
struct Node { Node *Next, *Previous; int Value; }; struct Triangle { int A[6], Beside[3], B[6]; unsigned char Used, C[7]; int Segment; }; struct Primitive { int A[7]; Vec Triangles; int B[6], Segments; };
extern "C" void __fastcall Function(Primitive* self); extern "C" void __fastcall PaintSegment(Primitive* self, void*, unsigned int start, int segment, Node** out); extern "C" Node** __fastcall NewList(Node** self, void*, const void* allocator); extern "C" void __fastcall EndList(Node** self);
//OWN 4
//X 00ac8170 PaintSegment 20
//X 0042ab58 NewList 12
//X 0042ab73 EndList 4
enum { MOST = 24 }; static Triangle g_now[MOST], g_want[MOST]; static Primitive g_self; static int g_order[MOST], g_found;
static void Paint(int start, int segment, int n) { int k = 0; g_found = 0; g_want[start].Segment = segment; g_order[g_found++] = start; while (k < g_found) { const Triangle& t = g_want[g_order[k++]]; for (int i = 0; i < 3; ++i) { int b = t.Beside[i]; if (b != -1 && g_want[b].Used && g_want[b].Segment == -1) { g_want[b].Segment = segment; g_order[g_found++] = b; } } } CHECK(g_found <= n); }
int main()
{
    CHECK(sizeof(Triangle) == 0x48 && &((Triangle*)0)->Used == (unsigned char*)0x3C && &((Triangle*)0)->Segment == (int*)0x44 && &((Primitive*)0)->Triangles == (Vec*)0x1C && &((Primitive*)0)->Segments == (int*)0x40); int many = 0, large = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        int n = Random(MOST + 1), i, k, links = 1 + Random(6); memset(g_now, 0x5A, sizeof g_now); for (i = 0; i < n; ++i) { g_now[i].Used = (unsigned char)(Random(6) ? 1 + Random(255) : 0); g_now[i].Segment = -1; for (k = 0; k < 3; ++k) g_now[i].Beside[k] = Random(6) < links ? Random(n) : -1; }
        memset(&g_self, 0x5A, sizeof g_self); g_self.Triangles.First = (char*)g_now; g_self.Triangles.Last = g_self.Triangles.End = (char*)(g_now + n); memcpy(g_want, g_now, sizeof g_now); FreshHeap();
        if (turn & 1) { int want = 0; for (i = 0; i < n; ++i) if (g_want[i].Used && g_want[i].Segment == -1) { Paint(i, want++, n); if (g_found > 4) ++large; } g_self.Segments = 99; Function(&g_self); CHECK(g_self.Segments == want); if (want > 4) ++many; }
        else if (n) { Node* list = (Node*)7; CHECK(NewList(&list, 0, 0) == &list && SizeOf(list) == 12 && list->Next == list && list->Previous == list); int old = Random(3); for (k = 0; k < old; ++k) { Node* d = (Node*)malloc(12); d->Value = -5 - k; d->Next = list; d->Previous = list->Previous; list->Previous->Next = d; list->Previous = d; }
            int start = Random(n), segment = Random(50); Paint(start, segment, n); PaintSegment(&g_self, 0, start, segment, &list); CHECK(g_self.Segments == 0x5A5A5A5A); Node *d = list->Next, *before = list; for (k = 0; k < old + g_found; ++k) { CHECK(d != list && d->Previous == before && d->Value == (k < old ? -5 - k : g_order[k - old])); before = d; d = d->Next; } CHECK(d == list && list->Previous == before); EndList(&list); }
        HeapIsEmpty(); CHECK(!memcmp(g_now, g_want, sizeof g_now)); if (g_fails > 10) break;
    }
    CHECK(many > 1000 && large > 1000);
