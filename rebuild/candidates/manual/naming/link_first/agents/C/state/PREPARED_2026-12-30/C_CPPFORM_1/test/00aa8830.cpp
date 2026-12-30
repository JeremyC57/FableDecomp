// Behaviour test for 0x00AA8830, CChunkedFileSuperChunk::ReadFromFile(stream, bytes, loader). It links the row's object.
// Streams of up to five chunks of four types, two of them registered, are read. A plain model writes down which calls the function has to make, in which order
// and with which values; then the list of the sub-chunks, their counts, their parent and all memory are compared.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Read@20=?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z")
#pragma comment(linker, "/alternatename:_RawTable=??_7CChunkedFileRawDataChunk@@6B@")
#pragma comment(linker, "/alternatename:?FindRegisteredSubChunkType@CChunkedFileSuperChunk@@ABEPBVCChunkedFileChunk@@PBD@Z=@Find@12")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseCreate@4")
#pragma comment(linker, "/alternatename:?ReadFromFile@CChunkedFileRawDataChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=@RawRead@20")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileRawDataChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileRawDataChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileRawDataChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileSuperChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RemoveAllSubChunks@CChunkedFileSuperChunk@@QAEXXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Loader { const void* Table; int ReadUnknown; char Supported[8]; };
struct Stream { const void* Table; unsigned long Pos; long Size; const unsigned char* Ptr; unsigned long ChunkPos; long Remaining; };
struct Chunk { const void* Table; char Type[5]; char Pad[3]; void* Parent; void* Data; unsigned long ByteSize; };
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { Chunk* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char Layouts[sizeof(Chunk) == 0x18 && sizeof(Super) == 0x2C && sizeof(Stream) == 0x18 && sizeof(Info) == 0x0C ? 1 : -1];
extern "C" void __fastcall Read(Super* super, int, Stream* is, unsigned long bytes, Loader* loader);
extern "C" const void* const RawTable[];

// Memory: every block is remembered with the way it was taken and given back.
static char g_heap[1 << 18]; static size_t g_used; static void* g_block[4096]; static int g_kind[4096], g_blocks, g_bad;   // kind: 1 malloc, 2 new, 0 given back
static void* Take(size_t size, int kind) { if (g_blocks == 4096 || g_used + size > sizeof g_heap) { std::printf("FAIL no memory\n"); std::exit(2); } void* p = g_heap + g_used; std::memset(p, 0xCD, size); g_used += (size + 7) & ~7u; g_block[g_blocks] = p; g_kind[g_blocks++] = kind; return p; }
static void Give(void* p, int kind) { if (!p) return; for (int i = 0; i < g_blocks; ++i) if (g_block[i] == p) { if (g_kind[i] != kind) g_bad = 1; g_kind[i] = 0; return; } g_bad = 1; }
extern "C" void* __cdecl malloc(size_t size) { return Take(size, 1); }
extern "C" void __cdecl free(void* p) { Give(p, 1); }
void* operator new(size_t size) { return Take(size, 2); }
void operator delete(void* p) { Give(p, 2); }

// Everything the function asks of the outside, in its order; the model below writes the same list.
struct Event { char What; unsigned long A, B; };
static Event g_seen[256], g_want[256]; static int g_seens, g_wants;
static void Seen(char what, unsigned long a, unsigned long b) { if (g_seens < 256) { Event e = { what, a, b }; g_seen[g_seens++] = e; } }
static void Want(char what, unsigned long a, unsigned long b) { if (g_wants < 256) { Event e = { what, a, b }; g_want[g_wants++] = e; } }

static unsigned char g_data[512]; static Stream g_stream; static Super g_super; static Loader g_loader;
static int g_window;                                                                          // bytes that lie ready after each step of the stream
static void Place(unsigned long pos) { g_stream.Pos = pos; g_stream.Ptr = g_data + pos; g_stream.ChunkPos = pos; g_stream.Remaining = g_window; }
static void __fastcall SetPosition(Stream* is, int, unsigned long pos) { if (is != &g_stream) g_bad = 1; Seen('S', pos, 0); Place(pos); }
static unsigned long __fastcall GetPosition(Stream* is) { if (is != &g_stream) g_bad = 1; Seen('G', is->Pos, 0); return is->Pos; }
extern "C" void __fastcall Overflow(Stream* is, int, unsigned char* to, long size)
{
    if (is != &g_stream || size != 4 || is->Remaining >= size) g_bad = 1;                     // only when the ready bytes do not suffice
    std::memcpy(to, g_data + is->Pos, size); Place(is->Pos + size);
}
static void* g_streamTable[12] = { Unexpected, SetPosition, GetPosition, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected };

static int g_eat;                                                                             // how far a chunk's own reader goes on; not always to the end of the chunk
static void Reader(Chunk* chunk, Stream* is, unsigned long bytes, Loader* loader, char what)
{
    if (is != &g_stream || loader != &g_loader || chunk->Parent == &g_super) g_bad = 1;       // the parent is set after the reading
    Seen(what, bytes, is->Pos); Place(is->Pos + g_eat);
}
static Chunk g_known[2], g_made[16]; static int g_mades;
static void __fastcall MadeRead(Chunk* chunk, int, Stream* is, unsigned long bytes, Loader* loader) { if (chunk != &g_made[g_mades - 1]) g_bad = 1; Reader(chunk, is, bytes, loader, 'M'); }
extern "C" void __fastcall RawRead(Chunk* chunk, int, Stream* is, unsigned long bytes, Loader* loader) { if (chunk->Table != RawTable || chunk->Data || chunk->ByteSize) g_bad = 1; Reader(chunk, is, bytes, loader, 'R'); }
static void* g_madeTable[11] = { Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, MadeRead, Unexpected, Unexpected, Unexpected };
static Chunk* __fastcall CreateNew(const Chunk* from) { Seen('C', from - g_known, 0); Chunk* p = &g_made[g_mades++]; *p = *from; p->Table = g_madeTable; return p; }
static void* g_knownTable[11] = { Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, Unexpected, CreateNew, Unexpected };
static unsigned long Word(const char* type) { unsigned long w; std::memcpy(&w, type, 4); return w; }
extern "C" const Chunk* __fastcall Find(const Super* super, int, const char* type)
{
    if (super != &g_super) g_bad = 1;
    Seen('F', Word(type), type[4]);
    for (int i = 0; i < 2; ++i) if (!std::memcmp(g_known[i].Type, type, 5)) return &g_known[i];
    return 0;
}
extern "C" void __fastcall BaseCreate(Chunk* chunk) { Seen('B', 0, 0); chunk->Table = 0; }

static const char* const g_types[4] = { "MTRL", "SUBM", "ABCD", "MTRX" };                     // the first two are registered
static int Run(int count, int kinds, int unknown, int window, int eat, int cut)
{
    std::memset(&g_super, 0xCD, sizeof g_super); std::memset(g_super.First, 0, sizeof g_super.First); Super before = g_super;
    std::memset(g_data, 0xEE, sizeof g_data); std::memset(g_made, 0xAB, sizeof g_made); g_seens = g_wants = g_mades = g_bad = 0; g_window = window; g_eat = eat;
    for (int i = 0; i < 2; ++i) { std::memset(&g_known[i], 0xAB, sizeof g_known[i]); g_known[i].Table = g_knownTable; std::memcpy(g_known[i].Type, g_types[i], 5); }
    Chunk known[2]; std::memcpy(known, g_known, sizeof known);
    const unsigned long start = 5; unsigned long pos = start; int kind[8]; unsigned long size[8];
    for (int i = 0; i < count; ++i) {
        kind[i] = kinds >> 2 * i & 3; size[i] = (i * 7 + kind[i] * 3) % 11;
        std::memcpy(g_data + pos, g_types[kind[i]], 4); std::memcpy(g_data + pos + 4, &size[i], 4); pos += 8 + size[i];
    }
    const unsigned long bytes = pos - start - (!count || !cut ? 0 : cut == 1 ? 1 : 7 + size[count - 1]);   // the count of bytes ends inside the last chunk, one byte before its end or one byte behind its start; the chunk is read whole
    // the model
    int kept[8], keeps = 0; pos = start;
    for (int i = 0; i < count; ++i) {
        pos += 8; Want('G', pos, 0); Want('F', Word(g_types[kind[i]]), 0);
        if (kind[i] < 2) { Want('C', kind[i], 0); Want('M', size[i], pos); Want('G', pos + eat, 0); kept[keeps++] = kind[i]; }
        else if (unknown) { Want('B', 0, 0); Want('R', size[i], pos); kept[keeps++] = kind[i]; }
        pos += size[i]; Want('S', pos, 0);
    }
    Loader loader = { 0, unknown, "3DMF" }; g_loader = loader;
    g_stream.Table = g_streamTable; g_stream.Size = sizeof g_data; Place(start);
    const int first = g_blocks; const size_t used = g_used;
    Read(&g_super, 0, &g_stream, bytes, &g_loader);
    // the list of calls, then what is kept
    if (g_bad) return __LINE__;
    if (g_seens != g_wants) return __LINE__;
    for (int i = 0; i < g_wants; ++i) if (g_seen[i].What != g_want[i].What || g_seen[i].A != g_want[i].A || g_seen[i].B != g_want[i].B) return __LINE__;
    if (g_stream.Pos != pos) return __LINE__;
    Pointer* list = g_super.First[0][0];
    if (g_super.First[0][1] - list != keeps || g_super.First[0][2] < g_super.First[0][1]) return __LINE__;
    int made = 0, raw = 0, blocks = 0, objects = 0;
    for (int i = 0; i < keeps; ++i) {
        Chunk* c = list[i].Data; Info* n = list[i].Count;
        if (!n || n->References != 1 || n->Data != c || c->Parent != &g_super || std::memcmp(c->Type, g_types[kept[i]], 5)) return __LINE__;
        if (kept[i] < 2) { if (c != &g_made[made++]) return __LINE__; }
        else { ++raw; if (c->Table != RawTable || c->Data || c->ByteSize) return __LINE__; }
        for (int k = 0; k < i; ++k) if (list[k].Data == c || list[k].Count == n) return __LINE__;
    }
    for (int i = first; i < g_blocks; ++i) { blocks += g_kind[i] == 1; objects += g_kind[i] == 2; }
    if (blocks != (keeps > 0) || objects != keeps + raw || made != g_mades) return __LINE__;    // the last block of the list, a count for each chunk, and the raw chunks
    if (std::memcmp(known, g_known, sizeof known)) return __LINE__;
    Super after = g_super; std::memset(after.First[0], 0, sizeof after.First[0]); if (std::memcmp(&after, &before, sizeof after)) return __LINE__;   // only the list of the sub-chunks changes
    g_blocks = first; g_used = used;
    return 0;
}

int main()
{
    int runs = 0;
    for (int count = 0; count <= 5; ++count) for (int kinds = 0; kinds < 1 << 2 * count; ++kinds) for (int unknown = 0; unknown < 2; ++unknown) {
        // ready bytes: none, too few for a word, just enough for one, for a header, plenty; a reader that stops early, at the start or goes too far
        static const int windows[5] = { 0, 3, 4, 8, 200 }, eats[3] = { 0, 2, 13 };
        const int line = Run(count, kinds, unknown, windows[runs % 5], eats[runs % 3], runs % 7 < 3 ? 0 : runs % 7 < 5 ? 1 : 2);
        if (line) { std::printf("00aa8830_TEST FAIL line %d count %d kinds %x unknown %d\n", line, count, kinds, unknown); return 1; }
        ++runs;
    }
    std::printf("00aa8830_TEST PASS\n");
    return 0;
}
