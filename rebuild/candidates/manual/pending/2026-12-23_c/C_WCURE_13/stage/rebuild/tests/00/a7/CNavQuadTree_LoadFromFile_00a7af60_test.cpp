// Links the row's object: CNavQuadTree::LoadFromFile(file, map index, area, process). Files of 1500 random maps (versions 5, 6 and 7): size of the map, regions, action points (moved by the map's place), layers with their tables of nodes, the node
// records (a switch from version 6 on, top level, blocked: the shared blocked node, else kind, level, layer, place, index and what the node's constructor reads), the end marker; the nodes of the tables get the table of indexes (the first node of
// an index stays, 0 is the blocked node), the switches are sorted and opened one by one. The clock is asked at fixed places, and the process may rest when 0.005 have gone by; it runs down, as the row wants it. A file of version 4 is refused.
// The file's members, the clock, the nodes' constructors, the tree's insert (it leaves the tree as it grows) and the sort are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
typedef unsigned __int64 Id; struct Array { char *first, *last, *end; }; struct Place { float X, Y; }; struct Point { float X, Y; long Layer; }; struct Entry { Id Key; struct Node* At; long Pad; }; struct Link { Link *Next, *Prev; unsigned long Region; Link* Joined; long C; };
struct Tree; struct Leaf { long Color; Leaf *Parent, *Left, *Right; long Key; Node* At; }; struct Tree { Leaf* Header; long Count; }; struct Node { void* const* Table; int Kind, Record; unsigned char A, Layer, B[2]; long Pad[4]; Entry *first, *last, *end; };
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; }; struct Cached { void* const* Table; long A[2]; void* Buffer; long B[2]; long Name; void* Object; Count* Info; long C[4]; };
struct Record { bool Top, Blocked, Leafy, Switch; unsigned char Level, Layer; float X, Y; long Index; int Ids; Id Keys[3]; unsigned char Data; };
void* __cdecl operator new(size_t size) { return malloc(size); } void __cdecl operator delete(void* p) { free(p); }
static unsigned char g_mem[0xA0], g_want[0xA0], g_data[4096]; static unsigned char* const g_self = g_mem + 8; static int g_size = 0, g_at = 0, g_version = 0, g_closed = 0, g_rest = 0, g_gone = 0, g_sorts = 0, g_file_ends = 0; static Record g_records[32]; static Node* g_nodes[32]; static int g_made = 0, g_order[32], g_converted = 0; static Node* g_convert[64]; static int g_opened = 0; static Id g_open[64];
static double g_times[128]; static int g_time = 0, g_time_at[128]; static char g_source; static Cached* g_file = 0;
struct Process { void* const* Table; }; static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); } static int g_rest_time[128]; static void __fastcall Rest(Process* self, int); static void* const g_process_table[6] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Rest, (void*)Wrong }; static Process g_process = { g_process_table };
static void __fastcall Rest(Process* self, int) { CHECK(self == &g_process); g_rest_time[g_rest++] = g_time - 1; }
static void __fastcall Convert(Node* self, int, const Tree* tree); extern "C" Node Blocked;
static void* const g_node_table[24] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Convert, (void*)Wrong };
Node Blocked = { g_node_table };
static Node* Find(const Tree* tree, long key) { const Leaf* l = tree->Header->Parent; while (l) { if (l->Key == key) return l->At; l = key < l->Key ? l->Left : l->Right; } return 0; }
static Node* First(long key) { if (key == 0) return &Blocked; int i; for (i = 0; i < g_made; ++i) if (g_records[g_order[i]].Index == key) return g_nodes[i]; return 0; }
static void __fastcall Convert(Node* self, int, const Tree* tree) { long k; for (k = -2; k < 12; ++k) CHECK(Find(tree, k) == First(k)); g_convert[g_converted++] = self; }
extern "C" void* const CachedTable[]; static void __fastcall InfoGone(void* object) { ++g_gone; CHECK(object == &g_closed); }
extern "C" void* __fastcall FileMake(Cached* self, int, long size) { CHECK(size == 307200); g_file = self; self->Table = CachedTable; self->Buffer = malloc(8); self->Name = 0x99; Count* c = (Count*)malloc(12); c->Refs = 1; c->Gone = InfoGone; c->Object = &g_closed; self->Object = &g_closed; self->Info = c; return self; }
extern "C" void __fastcall OpenFrom(Cached* self, int, void* file, void* process) { CHECK(self == g_file && file == &g_source && process == &g_process && g_at == 0); }
extern "C" long __fastcall Alignment(Cached* self, int) { CHECK(self == g_file); return 1; }
static void Take(void* to, long n) { CHECK(g_at + n <= g_size); if (g_at + n > g_size) { std::printf("past the end\n"); std::exit(1); } std::memcpy(to, g_data + g_at, n); g_at += n; }
extern "C" void __fastcall Read(Cached* self, int, void* to, long n, void* process) { CHECK(self == g_file && process == (g_at == 0 ? &g_process : 0)); Take(to, n); }
extern "C" void __fastcall Close(Cached* self, int) { CHECK(self == g_file); ++g_closed; } extern "C" void __fastcall NameGone(long* self, int) { CHECK(self == &g_file->Name && *self == 0x99); ++g_file_ends; } extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_file); ++g_file_ends; }
extern "C" double __cdecl GetTime() { g_time_at[g_time] = g_at; return g_times[g_time++]; }
extern "C" void __fastcall Reserve(Array* self, int, unsigned long n) { CHECK((void*)self == g_self + 0x50 && self->first == 0); if (n % 2 == 0 && n) { self->first = self->last = (char*)malloc(12 * n); self->end = self->first + 12 * n; } }
static Node* Make(Node* self, int kind, const Place* at, int level, int layer, Cached* file) { int i; const Record* r = 0; CHECK(file == g_file); for (i = 0; i < 32; ++i) if (g_order[g_made] == i) r = &g_records[i]; const float* map = (const float*)(g_self + 7); CHECK(r && at->X == r->X + map[0] && at->Y == r->Y + map[1] && (level & 255) == r->Level && (layer & 255) == r->Layer && kind == (r->Leafy ? r->Switch ? 2 : 1 : 0)); self->Table = g_node_table; self->Kind = kind; self->Record = g_order[g_made]; g_nodes[g_made++] = self; unsigned char c; Take(&c, 1); CHECK(c == r->Data); return self; }
extern "C" Node* __fastcall SwitchMake(Node* self, int, const Place* at, int level, int layer, Cached* file, const void* regions, int cost) { static Entry ids[32][3]; int i; CHECK(SizeOf(self) == 0x30 && regions == g_self + 0x74 && (cost & 255) == (g_version >= 7)); Make(self, 2, at, level, layer, file); const Record& r = g_records[self->Record]; self->first = ids[self->Record]; self->last = self->end = self->first + r.Ids; for (i = 0; i < r.Ids; ++i) { self->first[i].Key = r.Keys[i]; self->first[i].At = 0; } return self; }
extern "C" Node* __fastcall LeafMake(Node* self, int, const Place* at, int level, int layer, Cached* file, const void* regions, int cost) { CHECK(SizeOf(self) == 0x20 && regions == g_self + 0x74 && (cost & 255) == (g_version >= 7)); return Make(self, 1, at, level, layer, file); }
extern "C" Node* __fastcall QuadMake(Node* self, int, const Place* at, int level, int layer, Cached* file) { CHECK(SizeOf(self) == 0x20); return Make(self, 0, at, level, layer, file); }
extern "C" Leaf** __fastcall Insert(Tree* self, int, Leaf** result, Leaf* x, Leaf* y, const long* value, Leaf* w) { Leaf *h = self->Header, *z = (Leaf*)malloc(0x18); CHECK(w == 0); z->Color = 1; z->Parent = y; z->Left = z->Right = 0; z->Key = value[0]; z->At = (Node*)value[1]; if (y == h) h->Parent = h->Left = h->Right = z; else if (x || z->Key < y->Key) { y->Left = z; if (y == h->Left) h->Left = z; } else { y->Right = z; if (y == h->Right) h->Right = z; } ++self->Count; *result = z; return result; }
extern "C" void __fastcall Sort(Entry* first, Entry* last, int flag) { Array* a = (Array*)(g_self + 0x40); Entry *p, *q, e; ++g_sorts; CHECK((char*)first == a->first && (char*)last == a->last && (flag & 255) == 0x5A); for (p = first; p != last; ++p) for (q = p; q != first && q->Key < (q - 1)->Key; --q) { e = *q; *q = *(q - 1); *(q - 1) = e; } }
extern "C" void __fastcall Open(Node* self, int, Id id, int blocked) { const Record& r = g_records[self->Record]; int i; bool own = false; for (i = 0; i < r.Ids; ++i) own = own || r.Keys[i] == id; CHECK(self->Kind == 2 && own && (blocked & 255) == 0); g_open[g_opened++] = id; }
extern "C" bool __fastcall Row(void* self, int, void* file, long index, const long* area, void* process);
#pragma comment(linker, "/alternatename:@Row@24=?LoadFromFile@CNavQuadTree@@QAE_NAAVCAFile@@JABVC2DBoxI@@AAVCASuspendableProcess@@@Z")
#pragma comment(linker, "/alternatename:_CachedTable=??_7CCachedFile@@6B@")
#pragma comment(linker, "/alternatename:?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A=_Blocked")
#pragma comment(linker, "/alternatename:??0CCachedFile@@QAE@J@Z=@FileMake@12")
#pragma comment(linker, "/alternatename:?OpenFromFile@CCachedFile@@QAEXAAVCAFile@@PAVCASuspendableProcess@@@Z=@OpenFrom@16")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=@Alignment@8")
#pragma comment(linker, "/alternatename:?Read@CCachedFile@@UAEXPAXJPAVCASuspendableProcess@@@Z=@Read@20")
#pragma comment(linker, "/alternatename:?Close@CCachedFile@@UAEXXZ=@Close@8")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@NameGone@8")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_GetTime")
#pragma comment(linker, "/alternatename:?reserve@?$vector@VCNavigationPosition@@V?$allocator@VCNavigationPosition@@@std@@@std@@QAEXI@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:??0CNavSwitchableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@ABV?$list@VCNavRegion@@V?$allocator@VCNavRegion@@@std@@@std@@_N@Z=@SwitchMake@32")
#pragma comment(linker, "/alternatename:??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@ABV?$list@VCNavRegion@@V?$allocator@VCNavRegion@@@std@@@std@@_N@Z=@LeafMake@32")
#pragma comment(linker, "/alternatename:??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEAAVCAFile@@@Z=@QuadMake@24")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@JU?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJPAVCANavQuadTreeNode@@@2@0@Z=@Insert@28")
#pragma comment(linker, "/alternatename:?sort@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@1@0V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z=@Sort@12")
#pragma comment(linker, "/alternatename:?SetAsBlocked@CNavSwitchableLeafNode@@QAEX_K_N@Z=@Open@20")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??4?$vector@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@QAEAAV01@ABV01@@Z=_Never")
#pragma comment(linker, "/alternatename:??4?$vector@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@V?$allocator@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=_Never")
#pragma comment(linker, "/alternatename:??4?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetFileInformation@CAFile@@UAE?AVCFileInformation@@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@CCachedFile@@UBEPAVCAFile@@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPathname@CCachedFile@@UBE?AVCWideString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsOpen@CCachedFile@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetLength@CCachedFile@@UBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?SetLength@CCachedFile@@UAEXJ@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPosition@CCachedFile@@UBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?MovePosition@CCachedFile@@UAEXJ@Z=_Never")
#pragma comment(linker, "/alternatename:?SetPosition@CCachedFile@@UAEXJ@Z=_Never")
#pragma comment(linker, "/alternatename:?Write@CCachedFile@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Open@CCachedFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCCachedFile@@UAEPAXI@Z=_Never")
static unsigned long g_seed = 1; static int Next(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)(g_seed >> 16 & 0x7FFF) % n; }
static void Put(const void* p, int n) { std::memcpy(g_data + g_size, p, n); g_size += n; } static void PutLong(long v) { Put(&v, 4); } static void PutFloat(float v) { Put(&v, 4); } static void PutByte(int v) { g_data[g_size++] = (unsigned char)v; }
int main()
{
    int run, i, k; CHECK(sizeof(Entry) == 16 && sizeof(Link) == 0x14 && sizeof(Node) == 0x2C && (char*)&Blocked.Layer - (char*)&Blocked == 0xD);
    for (run = 0; run < 1500; ++run) {
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); std::memset(g_records, 0, sizeof(g_records)); g_size = g_at = g_closed = g_rest = g_gone = g_sorts = g_file_ends = g_made = g_converted = g_opened = g_time = 0; g_version = run % 10 == 9 ? 4 : 5 + run % 3; static const float sizes[4] = { 32, 64, 40, 96 }; float wide = sizes[Next(4)], high = sizes[Next(3)]; int per = (int)(wide / 32 * (high / 32)), layers = Next(4), regions = Next(4), points = Next(5), tops = per * layers, records = 0, times[128], nt = 0;
        long area[4] = { Next(1000) - 500, Next(1000) - 500, 7, 8 }; float mx = (float)area[0], my = (float)area[1]; PutLong(123456); PutLong(g_version); times[nt++] = g_size; PutFloat(wide); PutFloat(high); PutLong(regions); PutLong(points); Point want[8]; for (i = 0; i < points; ++i) { times[nt++] = g_size; float x = Next(100) / 4.0f, y = Next(100) / 8.0f; PutFloat(x); PutFloat(y); PutLong(i * 3); want[i].X = x + mx; want[i].Y = y + my; want[i].Layer = i * 3; }
        PutLong(layers); for (i = 0; i < layers; ++i) times[nt++] = g_size; int at = g_size, done = 0; PutLong(0); int slot[32], top = 0, made = 0; int last_blocked = -1;
        while (done < tops || Next(3)) { if (records >= 30) { if (done >= tops) break; } Record& r = g_records[records]; r.Top = done < tops && Next(4) != 0 || records >= 30 - tops && done < tops; if (records >= 30 && !r.Top) break; r.Switch = g_version >= 6 && Next(3) == 0; r.Blocked = Next(3) == 0; r.Leafy = Next(3) != 0; r.Level = (unsigned char)Next(256); r.Layer = (unsigned char)Next(256); r.X = Next(64) * 0.5f; r.Y = Next(64) * 0.25f; r.Index = Next(9); r.Data = (unsigned char)Next(256); r.Ids = r.Switch && r.Leafy ? Next(4) : 0; for (k = 0; k < r.Ids; ++k) r.Keys[k] = ((Id)Next(3) << 32) + (Id)(records * 8 + k) * 0x11111111u % 0xFFFFFFFFu;
            times[nt++] = g_size; if (g_version >= 6) PutByte(r.Switch ? 1 : 0); PutByte(r.Top ? 0x80 : 0); PutByte(r.Blocked ? 1 : 0); if (r.Blocked && !r.Switch) { slot[top] = -1; last_blocked = per ? done / per : 0; } else { PutByte(r.Leafy ? 1 : 0); PutByte(r.Level); PutByte(r.Layer); PutFloat(r.X); PutFloat(r.Y); PutLong(r.Index); PutByte(r.Data); g_order[made] = records; slot[top] = made++; } if (r.Top) { ++top; ++done; } ++records; if (records >= 31) break; }
        if (done < tops) continue; long count = records; std::memcpy(g_data + at, &count, 4); PutLong(-1); for (i = 0; i <= layers; ++i) times[nt++] = g_size; double now = 100; for (i = 0; i < nt; ++i) { g_times[i] = now; now -= Next(3) * 0.00390625 - 0.0009765625; }
        for (i = 0x1C; i < 0x28; ++i) g_self[i] = 0; for (i = 0x40; i < 0x4C; ++i) g_self[i] = 0; g_self[0x4D] = 0; for (i = 0x50; i < 0x5C; ++i) g_self[i] = 0; Link* head = (Link*)malloc(12); head->Next = head->Prev = head; *(Link**)(g_self + 0x74) = head; Blocked.Layer = 0xEE; std::memcpy(g_want, g_mem, sizeof(g_mem));
        bool said = Row(g_self, 0, &g_source, 3, area, &g_process); unsigned char* e = g_want + 8; *(long*)(e + 0x18) = 3; std::memcpy(e + 7, &mx, 4); std::memcpy(e + 0xB, &my, 4); CHECK(g_closed == 1 && g_gone == 1 && g_file_ends == 2 && g_wrong == 0 && said == (g_version > 4));
        if (g_version == 4) { CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0 && g_at == 8 && g_time == 0 && Live() == 1); continue; }
        CHECK(g_at == g_size && g_made == made && g_time == nt); for (i = 0; i < nt; ++i) CHECK(g_time_at[i] == times[i]); double last = g_times[0]; int rests = 0; for (i = 1; i < nt; ++i) if (last - g_times[i] >= 0.005) { CHECK(rests < g_rest && g_rest_time[rests] == i); ++rests; last = g_times[i]; } CHECK(rests == g_rest); CHECK(Blocked.Layer == (last_blocked < 0 ? 0xEE : last_blocked));
        Array *la = (Array*)(g_self + 0x1C), *sw = (Array*)(g_self + 0x40), *po = (Array*)(g_self + 0x50); Link* l = head; for (i = 0; i < regions; ++i) { Link* p = l; l = l->Next; CHECK(l->Prev == p && l->Region == (0x30000u ^ (unsigned)(i + 1)) && l->C == 0 && l->Joined->Next == l->Joined && l->Joined->Prev == l->Joined && SizeOf(l) == 0x14); } CHECK(l->Next == head && head->Prev == l);
        CHECK(po->last - po->first == 12 * points && (points == 0 || std::memcmp(po->first, want, 12 * points) == 0)); CHECK(la->last - la->first == 0x28 * layers && g_converted == tops); int blocks = 1 + 2 * regions + made + (points != 0) + (layers != 0), ids = 0;
        for (i = 0; i < layers; ++i) { Array* n = (Array*)(la->first + 0x28 * i); CHECK(n->last - n->first == 4 * per); blocks += n->first != 0; for (k = 3; k < 9; ++k) CHECK(((long*)n)[k] == 0); for (k = 0; k < per; ++k) { Node* x = slot[i * per + k] < 0 ? &Blocked : g_nodes[slot[i * per + k]]; CHECK(((Node**)n->first)[k] == x && g_convert[i * per + k] == x); } }
        for (i = 0; i < made; ++i) if (g_nodes[i]->Kind == 2) ids += g_records[g_order[i]].Ids; CHECK(sw->last - sw->first == 16 * ids && g_opened == ids && g_sorts == (ids != 0)); for (i = 0; i < ids; ++i) { Entry* x = (Entry*)sw->first + i; CHECK(x->Key == g_open[i] && x->At->Kind == 2 && (i == 0 || g_open[i - 1] <= g_open[i])); } blocks += sw->first != 0;
        std::memcpy(e + 0x1C, la, 12); std::memcpy(e + 0x40, sw, 12); std::memcpy(e + 0x50, po, 12); std::memcpy(e + 0x10, &wide, 4); std::memcpy(e + 0x14, &high, 4); e[4] = 1; CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0 && Live() == blocks);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a7af60_TEST PASS\n");
    return 0;
}
