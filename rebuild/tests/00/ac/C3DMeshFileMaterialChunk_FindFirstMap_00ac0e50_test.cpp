// Behaviour test for 0x00AC0E50, C3DMeshFileMaterialChunk::FindFirstMap() const. It links the row's object.
// Of the children only the first of type "MMAP" is returned, with one reference more; without such a child the pointer is null in both halves.
// The pointer goes to the place that the caller names, and no reference is left over.
// The counted pointer and its block as engine/CCountedPointer.h has them.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?FindFirstMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@XZ")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=@First@16")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=_Unexpected")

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
extern "C" Pointer* __fastcall Run(Chunk* parent, int, Pointer* to);
#define CHECK(x) if (!(x)) { std::printf("00ac0e50_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const char* const other[] = { "PRIM", "VERT", "TRIS", "MMAP", "AOBJ", "MMAP ", "MMA" };
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk parent, c[4]; Pointer got; Make(&parent, "ROOT", 0); Make(&c[0], "NONE", &parent); Make(&c[1], "MMAP", &parent); Make(&c[2], "NONE", &parent); Make(&c[3], "MMAP", &parent);
        std::memset(&got, 0xCD, sizeof got); g_firsts = 0; CHECK(Run(&parent, 0, &got) == &got);
        CHECK(got.Data == &c[1] && got.Info == c[1].Info && got.Info->Count == 1 + g_held && g_firsts == 1);
        CHECK(!g_bad && !g_frees && c[1].Alive && c[3].Info->Count == g_held);
        for (int i = 0; i < 7; ++i) {
            if (!std::strcmp(other[i], "MMAP")) continue;
            Chunk alone, d; Make(&alone, "ROOT", 0); Make(&d, other[i], &alone); std::memset(&got, 0xCD, sizeof got);
            CHECK(Run(&alone, 0, &got) == &got && !got.Data && !got.Info && d.Info->Count == g_held);
        }
    }
    std::printf("00ac0e50_TEST PASS\n");
    return 0;
}
