// Behaviour test for 0x00ABC1B0, C3DMeshFileSubMeshChunk::CountTriangles() const. It links the row's object.
// Primitives with the triangle lists 2 + 4, none and 1 + 0 + 6 count 13; without a primitive the count is 0.
// Every reference that the finders hand out is given back, once, whether the tree holds the chunks too or not.
// The next primitive is asked for while the last pointer of the triangles still stands, so only the order of the finders is free of a trace here.
// The counted pointer and its block as engine/CCountedPointer.h has them.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?CountTriangles@C3DMeshFileSubMeshChunk@@QBEKXZ")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=@First@16")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=@Next@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Chunk;
struct Pointer { Chunk* Data; Block* Info; };
struct Chunk { char Raw[0x50]; const char* Type; Chunk* Child[6]; int Children; Chunk* Parent; Block* Info; bool Alive; int Deaths; };
static Block* g_freed[64]; static int g_frees, g_bad, g_firsts, g_nexts, g_held;     // g_held 1: the tree keeps one reference to every chunk; 0: only the pointers hold them
static void __fastcall Die(void* p) { Chunk* c = static_cast<Chunk*>(p); if (!c->Alive) g_bad = 1; c->Alive = false; ++c->Deaths; }
void operator delete(void* p) { if (!p) return; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) g_bad = 1; if (g_frees < 64) g_freed[g_frees++] = static_cast<Block*>(p); else g_bad = 1; }
static void Make(Chunk* c, const char* type, Chunk* parent)
{
    static Block blocks[256]; static int used; if (used == 256) { std::printf("FAIL no block\n"); std::exit(2); }
    std::memset(c, 0, sizeof *c); c->Type = type; c->Parent = parent; c->Alive = true; c->Info = &blocks[used++]; c->Info->Count = g_held; c->Info->Delete = &Die; c->Info->Data = c;
    if (parent) parent->Child[parent->Children++] = c;
}
static Pointer* Hand(Pointer* to, Chunk* c) { to->Data = c; to->Info = c ? c->Info : 0; if (c) { if (!c->Alive) g_bad = 1; ++c->Info->Count; } return to; }
static bool Back(Chunk* c) { return g_held ? c->Alive && c->Info->Count == 1 : !c->Alive && c->Deaths == 1 && c->Info->Count == 0; }   // every reference that was handed out is given back, once
extern "C" Pointer* __fastcall First(Chunk* parent, int, Pointer* to, const char* type)
{
    ++g_firsts; for (int i = 0; i < parent->Children; ++i) if (!std::strcmp(parent->Child[i]->Type, type)) return Hand(to, parent->Child[i]);
    return Hand(to, 0);
}
extern "C" Pointer* __fastcall Next(Chunk* parent, int, Pointer* to, const Pointer* previous)
{
    ++g_nexts; if (!previous->Data || !previous->Data->Alive || previous->Info != previous->Data->Info || previous->Info->Count < 1) { g_bad = 1; return Hand(to, 0); }
    int i = 0; while (i < parent->Children && parent->Child[i] != previous->Data) ++i;
    for (++i; i < parent->Children; ++i) if (!std::strcmp(parent->Child[i]->Type, previous->Data->Type)) return Hand(to, parent->Child[i]);
    return Hand(to, 0);
}
extern "C" unsigned long __fastcall Run(const Chunk* mesh);
#define CHECK(x) if (!(x)) { std::printf("00abc1b0_TEST FAIL line %d\n", __LINE__); return 1; }
static void Triangles(Chunk* c, int n) { static char v[6 * 16]; char* p[2] = { v + 6, v + 6 + 6 * n }; std::memcpy(c->Raw + 0x2C, p, sizeof p); }

int main()
{
    static const int n[3][3] = { { 2, 4, -1 }, { -1, -1, -1 }, { 1, 0, 6 } };
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk mesh, bone, prim[3], list[3][3], other[3]; g_frees = g_firsts = g_nexts = 0; Make(&mesh, "SUBM", 0); Make(&bone, "BONE", &mesh); int lists = 0;
        for (int i = 0; i < 3; ++i) {
            Make(&prim[i], "PRIM", &mesh); Make(&other[i], "VERT", &prim[i]); Triangles(&other[i], 9);
            for (int j = 0; j < 3 && n[i][j] >= 0; ++j, ++lists) { Make(&list[i][j], "TRIS", &prim[i]); Triangles(&list[i][j], n[i][j]); }
        }
        CHECK(Run(&mesh) == 13 && !g_bad && g_firsts == 4 && g_nexts == 3 + lists && g_frees == (g_held ? 0 : 3 + lists));
        for (int i = 0; i < 3; ++i) { CHECK(Back(&prim[i]) && other[i].Alive && other[i].Info->Count == g_held); for (int j = 0; j < 3 && n[i][j] >= 0; ++j) CHECK(Back(&list[i][j])); }
        Chunk empty, b; Make(&empty, "SUBM", 0); Make(&b, "BONE", &empty); CHECK(Run(&empty) == 0 && !g_bad);
    }
    std::printf("00abc1b0_TEST PASS\n");
    return 0;
}
