// Behaviour test for 0x00AC1160, C3DMeshFileMaterialChunk::GetMap(type) const. It links the row's object.
// Of the maps with the types 0, 2, 1 and 2 the first one of the type asked for is returned, with one reference more; for type 3 the pointer is null.
// The maps in front are given back, and those behind are not looked at.
// The counted pointer and its block as engine/CCountedPointer.h has them.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?GetMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=@First@16")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=@Next@16")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=_Unexpected")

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
extern "C" Pointer* __fastcall Run(Chunk* material, int, Pointer* to, int type);
#define CHECK(x) if (!(x)) { std::printf("00ac1160_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const int type[] = { 0, 2, 1, 2 }, at[] = { 0, 2, 1, 4 };
    for (g_held = 0; g_held < 2; ++g_held) for (int want = 0; want < 4; ++want) {
        Chunk material, other, map[4]; Pointer got; g_frees = g_firsts = g_nexts = 0; Make(&material, "MTRL", 0); Make(&other, "NONE", &material); std::memcpy(other.Raw + 0x2C, &want, 4);
        for (int i = 0; i < 4; ++i) { Make(&map[i], "MMAP", &material); std::memcpy(map[i].Raw + 0x2C, &type[i], 4); }
        std::memset(&got, 0xCD, sizeof got); CHECK(Run(&material, 0, &got, want) == &got && !g_bad);
        int k = at[want]; CHECK(g_firsts == 1 && g_nexts == k && g_frees == (g_held ? 0 : k));
        CHECK(k < 4 ? got.Data == &map[k] && got.Info == map[k].Info && got.Info->Count == 1 + g_held && map[k].Alive : !got.Data && !got.Info);
        for (int i = 0; i < 4; ++i) CHECK(i < k ? Back(&map[i]) : i == k || (map[i].Alive && map[i].Info->Count == g_held));
        CHECK(other.Alive && other.Info->Count == g_held);
    }
    for (g_held = 0; g_held < 2; ++g_held) { Chunk empty; Pointer got; Make(&empty, "MTRL", 0); std::memset(&got, 0xCD, sizeof got); CHECK(Run(&empty, 0, &got, 0) == &got && !got.Data && !got.Info && !g_bad); }
    std::printf("00ac1160_TEST PASS\n");
    return 0;
}
