// Links the row's object: CEnginePrimitiveAttachmentManager::UpdatePrimitives(cameras, interpolation). A record whose primitive nobody else uses is taken out, ended by its table entry 0 and freed. Any other one: its sphere is the parent's (an animated mesh,
// direct or by its index: centre through the interpolated transform, radius times scale) grown by twice the output's radius; it is visible when any camera is nearer than the drawing distance and does not clip the sphere by
// near, far or one of four planes; then the output is updated. The output's lowest flag becomes the answer. All numbers are small and whole, so the sums are exact.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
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
struct Output { void* const* Table; unsigned long a[5]; float Distance; unsigned long b[6]; unsigned char Flags, c[3]; float Radius; bool Has; };
struct Mesh { unsigned long a[10]; float Centre[3], Plain, Safe; };
struct Parent { void* const* Table; unsigned long a[19]; Mesh* Info; unsigned long b; float Scale; float Move[12]; Parent* Part; };
struct Attached { unsigned long a; long Refs; unsigned long b[28]; long Kind; unsigned long c[2]; Parent* Handle; long Index; unsigned long d; Output* Out; };
struct Node { Node *Next, *Prev; void* const* Table; unsigned long a; Attached* Item; };
struct Camera { unsigned long a[21]; float Pos[3]; unsigned long b[3]; float Near, Far; unsigned long c[80]; float Planes[20]; };         // +0x1b4 forward, +0x1c0, +0x1d0, +0x1e0, +0x1f0
struct Manager { unsigned long a[4]; Node* Head; };
struct Cameras { Camera **first, **last, **end; };
static Output g_outs[5]; static Mesh g_meshes[5]; static Parent g_parents[5], g_parts[5]; static Attached g_items[5]; static Camera g_cameras[2]; static int g_updates[5], g_ended = 0; static void* g_table[1];
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); }
static bool __fastcall Radius(Output* self, int, float* to) { *to = self->Radius; return self->Has; }
static Parent* __fastcall Part(Parent* self, int, long index) { CHECK(index == 3); return self->Part; }
static void __fastcall Transform(Parent* self, int, float* to, float interpolation, bool flag) { CHECK(interpolation == 0.75f && flag); std::memcpy(to, self->Move, 48); }
static void* __fastcall End(void* const** self, int, unsigned int flags) { CHECK(flags == 0 && *self == g_table); ++g_ended; return self; }
extern "C" void __fastcall Update(Attached* self, int, float interpolation) { CHECK(interpolation == 0.75f); ++g_updates[self - g_items]; }
extern "C" void __fastcall Row(Manager* self, int, const Cameras* cameras, float interpolation);
#pragma comment(linker, "/alternatename:@Row@16=?UpdatePrimitives@CEnginePrimitiveAttachmentManager@@QAEXABV?$CArray@PAVCEngineCamera@@@@M@Z")
#pragma comment(linker, "/alternatename:?UpdateOutputPrimitive@CEngineInternalAttachedPrimitive@@QAEXM@Z=@Update@12")
static unsigned long g_random = 1; static int Any(int low, int high) { g_random = g_random * 1103515245 + 12345; return low + (int)((g_random >> 16) % (unsigned)(high - low + 1)); }
static double Dot(const float* a, const double* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static bool Visible(const Attached& item, int cameras)
{
    const Parent* p = item.Kind != 2 ? 0 : item.Index == -1 ? item.Handle : item.Handle->Part; if (!p || !item.Out->Has) return false; double c[3], r = p->Info->Safe * p->Scale + 2 * item.Out->Radius, d[3]; int i, j;
    for (i = 0; i < 3; ++i) c[i] = p->Info->Centre[0] * p->Move[i] + p->Info->Centre[1] * p->Move[3 + i] + p->Info->Centre[2] * p->Move[6 + i] + p->Move[9 + i];
    for (i = 0; i < cameras; ++i) {
        const Camera& m = g_cameras[i]; for (j = 0; j < 3; ++j) d[j] = c[j] - m.Pos[j]; double room = item.Out->Distance - r; if (room <= 0 || d[0] * d[0] + d[1] * d[1] + d[2] * d[2] >= room * room) continue;
        double f = Dot(m.Planes, d); if (f + r < m.Near || f - r > m.Far) continue; if (Dot(m.Planes + 3, d) > r || Dot(m.Planes + 7, d) > r || Dot(m.Planes + 11, d) > r || Dot(m.Planes + 15, d) > r) continue; return true;
    }
    return false;
}
int main()
{
    static void *out[20], *parent[34]; int i, j, round, seen = 0, hidden = 0; for (i = 0; i < 20; ++i) out[i] = (void*)Wrong; out[19] = (void*)Radius; for (i = 0; i < 34; ++i) parent[i] = (void*)Wrong; parent[12] = (void*)Part; parent[33] = (void*)Transform; g_table[0] = (void*)End;
    for (round = 0; round < 6000; ++round) {
        NewHeap(); int n = round % 6, cameras = (round / 6) % 3; Manager self; Node* head = (Node*)malloc(sizeof(Node)); Node* at = head; Node* nodes[5]; self.Head = head; g_ended = 0;
        for (i = 0; i < 2; ++i) { Camera& m = g_cameras[i]; for (j = 0; j < 3; ++j) m.Pos[j] = (float)Any(-6, 6); m.Near = (float)Any(-4, 4); m.Far = (float)Any(4, 30); for (j = 0; j < 20; ++j) m.Planes[j] = (float)Any(-1, 1); }
        for (i = 0; i < n; ++i) {
            Attached& a = g_items[i]; Output& o = g_outs[i]; Mesh& m = g_meshes[i]; std::memset(&a, 0x5A, sizeof(a)); g_updates[i] = 0; o.Table = out; o.Distance = (float)Any(6, 40); o.Radius = (float)Any(0, 3); o.Has = Any(0, 9) != 0; o.Flags = (unsigned char)Any(0, 255); m.Plain = 1000; m.Safe = (float)Any(0, 4); for (j = 0; j < 3; ++j) m.Centre[j] = (float)Any(-3, 3);
            for (j = 0; j < 2; ++j) { Parent& p = j ? g_parts[i] : g_parents[i]; int k; p.Table = parent; p.Info = &m; p.Scale = (float)Any(1, 2); p.Part = Any(0, 5) ? &g_parts[i] : 0; for (k = 0; k < 12; ++k) p.Move[k] = (float)Any(-1, k < 9 ? 1 : 4); }
            a.Refs = Any(0, 6); a.Kind = Any(0, 5) ? 2 : Any(0, 3); a.Handle = &g_parents[i]; a.Index = Any(0, 1) ? 3 : -1; a.Out = &o; nodes[i] = (Node*)malloc(sizeof(Node)); nodes[i]->Table = g_table; nodes[i]->Item = Any(0, 9) ? &a : 0; at->Next = nodes[i]; nodes[i]->Prev = at; at = nodes[i];
        }
        at->Next = head; head->Prev = at; unsigned char flags[5]; bool gone[5]; for (i = 0; i < n; ++i) { flags[i] = g_outs[i].Flags; gone[i] = nodes[i]->Item == 0 || g_items[i].Refs <= 1; } Camera* list[2] = { &g_cameras[0], &g_cameras[1] }; Cameras c = { list, list + cameras, list + 2 };
        Row(&self, 0, &c, 0.75f); at = head; int left = 1;
        for (i = 0; i < n; ++i) { if (gone[i]) { CHECK(g_updates[i] == 0 && g_outs[i].Flags == flags[i]); continue; } bool v = Visible(g_items[i], cameras); if (v) ++seen; else ++hidden; ++left; CHECK(at->Next == nodes[i] && nodes[i]->Prev == at); at = nodes[i]; CHECK(g_updates[i] == v && g_outs[i].Flags == (unsigned char)((flags[i] & 0xFE) | (v ? 1 : 0))); }
        CHECK(at->Next == head && head->Prev == at && self.Head == head && Live() == left && g_ended == n + 1 - left && g_wrong == 0);
    }
    CHECK(seen > 500 && hidden > 500); if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b39fb0_TEST PASS\n");
    return 0;
}
