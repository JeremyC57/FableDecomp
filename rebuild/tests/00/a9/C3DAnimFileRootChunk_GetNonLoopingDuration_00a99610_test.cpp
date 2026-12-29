// Behaviour test for 0x00A99610, C3DAnimFileRootChunk::GetNonLoopingDuration() const. It links the row's object.
// The first sequence of the first object counts: 31 matrices at 30 samples per second last 1 second, one matrix lasts 0, none gives -1 / samples.
// Both pointers are given back, once.
// The counted pointer and its block as engine/CCountedPointer.h has them.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?GetNonLoopingDuration@C3DAnimFileRootChunk@@QBEMXZ")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=@First@16")
#pragma comment(linker, "/alternatename:?FindFirstSequence@C3DAnimFileObjectChunk@@QBE?AV?$CCountedPointer@$$CBVC3DAnimFileSequenceChunk@@@@XZ=@Sequence@12")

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
extern "C" Pointer* __fastcall Sequence(Chunk* object, int, Pointer* to) { ++g_nexts; return First(object, 0, to, "ASEQ"); }
extern "C" float __fastcall Run(const Chunk* root);
#define CHECK(x) if (!(x)) { std::printf("00a99610_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const int n[] = { 31, 1, 0, 16 }; static const float rate[] = { 30.0f, 15.0f, 4.0f, 2.0f }, length[] = { 1.0f, 0.0f, -0.25f, 7.5f };
    static char matrices[48 * 40];
    for (g_held = 0; g_held < 2; ++g_held) for (int i = 0; i < 4; ++i) {
        Chunk root, other, object[2], mask, sequence[2]; g_frees = g_firsts = g_nexts = 0;
        Make(&root, "ANRT", 0); Make(&other, "NONE", &root); Make(&object[0], "AOBJ", &root); Make(&object[1], "AOBJ", &root); Make(&mask, "NONE", &object[0]); Make(&sequence[0], "ASEQ", &object[0]); Make(&sequence[1], "ASEQ", &object[0]);
        for (int k = 0; k < 2; ++k) { char* p[2] = { matrices, matrices + 48 * (n[i] + 3 * k) }; std::memcpy(sequence[k].Raw + 0x40, p, sizeof p); std::memcpy(sequence[k].Raw + 0x38, &rate[i], 4); }
        CHECK(Run(&root) == length[i]);
        CHECK(!g_bad && g_firsts == 2 && g_nexts == 1 && g_frees == (g_held ? 0 : 2) && Back(&object[0]) && Back(&sequence[0]));
        CHECK(object[1].Alive && object[1].Info->Count == g_held && sequence[1].Alive && sequence[1].Info->Count == g_held);
    }
    std::printf("00a99610_TEST PASS\n");
    return 0;
}
