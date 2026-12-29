// Behaviour test for 0x00AC0D70, C3DMeshFileMaterialChunk::FindNextMap(previous). It links the row's object.
// The next child of the type of `previous` is returned, with one reference more, and null after the last one.
// `previous` keeps its reference, and no reference is left over.
// The counted pointer and its block as engine/CCountedPointer.h has them.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?FindNextMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@ABV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@@Z")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=@Next@16")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Unexpected")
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
extern "C" Pointer* __fastcall Next(Chunk* parent, int, Pointer* to, const Pointer* previous)
{
    ++g_nexts; if (!previous->Data || !previous->Data->Alive || previous->Info != previous->Data->Info || previous->Info->Count < 1) { g_bad = 1; return Hand(to, 0); }
    int i = 0; while (i < parent->Children && parent->Child[i] != previous->Data) ++i;
    for (++i; i < parent->Children; ++i) if (!std::strcmp(parent->Child[i]->Type, previous->Data->Type)) return Hand(to, parent->Child[i]);
    return Hand(to, 0);
}
extern "C" Pointer* __fastcall Run(Chunk* parent, int, Pointer* to, const Pointer* previous);
#define CHECK(x) if (!(x)) { std::printf("00ac0d70_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk parent, c[5]; Pointer got, last, previous; Make(&parent, "ROOT", 0); Make(&c[0], "MMAP", &parent); Make(&c[1], "MMAP", &parent); Make(&c[2], "NONE", &parent); Make(&c[3], "MMAP", &parent); Make(&c[4], "NONE", &parent);
        Hand(&previous, &c[1]); std::memset(&got, 0xCD, sizeof got); g_nexts = 0; CHECK(Run(&parent, 0, &got, &previous) == &got);
        CHECK(got.Data == &c[3] && got.Info == c[3].Info && got.Info->Count == 1 + g_held && g_nexts == 1);
        CHECK(previous.Data == &c[1] && previous.Info == c[1].Info && previous.Info->Count == 1 + g_held);
        std::memset(&last, 0xCD, sizeof last); CHECK(Run(&parent, 0, &last, &got) == &last && !last.Data && !last.Info);
        CHECK(!g_bad && !g_frees && c[1].Alive && c[3].Alive && got.Info->Count == 1 + g_held && c[0].Info->Count == g_held);
    }
    std::printf("00ac0d70_TEST PASS\n");
    return 0;
}
