# mkb6.py : the tests of the six thin rows of the chunk file that keep their text (b/ROW.cpp)
import os
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CPPFORM_1/b/'
KEEP='//@K _malloc _free __purecall ??2@YAPAXI@Z ??3@YAXPAX@Z ??_V@YAXPAX@Z ___security_cookie @__security_check_cookie@4\n'
CH='struct Chunk { const void* Table; char Type[5]; char Pad[3]; void* Parent; unsigned long Rest[8]; };   // Rest: +0x10, the members of the derived class\ntypedef char ChunkLayout[sizeof(Chunk) == 0x30 ? 1 : -1];\n'
CK='#define CHECK(x) if (!(x)) { std::printf("@A_TEST FAIL line %d\\n", __LINE__); return 1; }\n'
def w(a,head,sym,body): open(K+a+'.cpp','w').write(head+sym+KEEP+(body+'').replace('@A',a))
w('00aa7710',"// Behaviour test for 0x00AA7710, CChunkedFileRawDataChunk::~CChunkedFileRawDataChunk(). It links the row's object.\n// The data block is given back with delete[], once, also when there is none; then the object is a CChunkedFileChunk and the base is destroyed.\n",
"//@T @Destroy@4 ??1CChunkedFileRawDataChunk@@UAE@XZ\n//@T _Table ??_7CChunkedFileRawDataChunk@@6B@\n//@T _BaseTable ??_7CChunkedFileChunk@@6B@\n//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseDestroy@4\n",
CH+'''extern "C" void __fastcall Destroy(Chunk* chunk);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];
static Chunk g_chunk; static int g_arrays, g_bases, g_bad; static void* g_data;
void operator delete[](void* block) { if (block != g_data || g_bases || g_chunk.Table != Table) g_bad = 1; ++g_arrays; }
extern "C" void __fastcall BaseDestroy(Chunk* chunk) { if (chunk != &g_chunk || chunk->Table != BaseTable) g_bad = 1; ++g_bases; }
'''+CK+'''
int main()
{
    static char data[7];
    for (int i = 0; i < 2; ++i) {
        std::memset(&g_chunk, 0xCD, sizeof g_chunk); g_chunk.Table = 0; g_data = i ? data : 0; g_chunk.Rest[0] = reinterpret_cast<unsigned long>(g_data); g_arrays = g_bases = g_bad = 0;
        Destroy(&g_chunk);
        CHECK(!g_bad && g_bases == 1 && g_arrays == 1);
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
w('00aa8d80',"// Behaviour test for 0x00AA8D80, the scalar deleting destructor of CChunkedFileRawDataChunk. It links the row's object.\n// The data block is given back with delete[], the base is destroyed, and with bit 0 of the flags the object is deleted after that; the object is returned.\n",
"//@T @Run@12 ??_GCChunkedFileRawDataChunk@@UAEPAXI@Z\n//@T _Table ??_7CChunkedFileRawDataChunk@@6B@\n//@T _BaseTable ??_7CChunkedFileChunk@@6B@\n//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseDestroy@4\n",
CH+'''extern "C" Chunk* __fastcall Run(Chunk* chunk, int, unsigned int flags);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];
static Chunk g_chunk; static int g_arrays, g_bases, g_deletes, g_bad; static void* g_data;
void operator delete[](void* block) { if (block != g_data || g_bases || g_deletes || g_chunk.Table != Table) g_bad = 1; ++g_arrays; }
void operator delete(void* block) { if (block != &g_chunk || g_bases != 1) g_bad = 1; ++g_deletes; }
extern "C" void __fastcall BaseDestroy(Chunk* chunk) { if (chunk != &g_chunk || chunk->Table != BaseTable || g_deletes) g_bad = 1; ++g_bases; }
'''+CK+'''
int main()
{
    static char data[7];
    for (int i = 0; i < 2; ++i) for (unsigned int flags = 0; flags < 4; ++flags) {
        std::memset(&g_chunk, 0xCD, sizeof g_chunk); g_data = i ? data : 0; g_chunk.Rest[0] = reinterpret_cast<unsigned long>(g_data); g_arrays = g_bases = g_deletes = g_bad = 0;
        CHECK(Run(&g_chunk, 0, flags) == &g_chunk);
        CHECK(!g_bad && g_bases == 1 && g_arrays == 1 && g_deletes == int(flags & 1));
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
w('00aa8d50',"// Behaviour test for 0x00AA8D50, the scalar deleting destructor of CChunkedFileChunk. It links the row's object.\n// The base is destroyed, and with bit 0 of the flags the object is deleted after that; the object is returned and nothing else of it is written.\n",
"//@T @Run@12 ??_GCChunkedFileChunk@@UAEPAXI@Z\n//@T _BaseTable ??_7CChunkedFileChunk@@6B@\n//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseDestroy@4\n",
CH+'''extern "C" Chunk* __fastcall Run(Chunk* chunk, int, unsigned int flags);
extern "C" const void* const BaseTable[];
static Chunk g_chunk; static int g_bases, g_deletes, g_bad;
void operator delete(void* block) { if (block != &g_chunk || g_bases != 1) g_bad = 1; ++g_deletes; }
extern "C" void __fastcall BaseDestroy(Chunk* chunk) { if (chunk != &g_chunk || chunk->Table != BaseTable || g_deletes) g_bad = 1; ++g_bases; }
'''+CK+'''
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        Chunk before; std::memset(&g_chunk, 0xCD, sizeof g_chunk); before = g_chunk; g_bases = g_deletes = g_bad = 0;
        CHECK(Run(&g_chunk, 0, flags) == &g_chunk);
        CHECK(!g_bad && g_bases == 1 && g_deletes == int(flags & 1));
        before.Table = g_chunk.Table; CHECK(!std::memcmp(&before, &g_chunk, sizeof before));   // the object is a static one here, it is still there
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
w('00aa7850',"// Behaviour test for 0x00AA7850, CChunkedFileRawDataChunk::CreateNewInstance() const. It links the row's object.\n// A new raw data chunk of the same type, 0x18 bytes, without parent and data; the old one stays as it is. No memory: null is returned and nothing is constructed.\n",
"//@T @Create@4 ?CreateNewInstance@CChunkedFileRawDataChunk@@UBEPAVCChunkedFileChunk@@XZ\n//@T _Table ??_7CChunkedFileRawDataChunk@@6B@\n//@S ??0CBaseClassNonCopyable@@IAE@XZ @BaseConstruct@4\n",
CH+'''extern "C" Chunk* __fastcall Create(const Chunk* chunk);
extern "C" const void* const Table[];
static Chunk g_new; static void* g_give; static int g_news, g_bases, g_bad;
void* operator new(size_t size) { if (size != 0x18 || g_bases) g_bad = 1; ++g_news; return g_give; }
extern "C" void* __fastcall BaseConstruct(Chunk* chunk) { if (chunk != &g_new || g_news != 1) g_bad = 1; ++g_bases; return chunk; }
'''+CK+'''
int main()
{
    static const char texts[3][5] = { "VERT", "A\\0BC", "" };
    for (int i = 0; i < 3; ++i) {
        Chunk old, same, before; std::memset(&old, 0xAB, sizeof old); std::memcpy(old.Type, texts[i], 5); same = old;
        std::memset(&g_new, 0xCD, sizeof g_new); before = g_new; g_give = &g_new; g_news = g_bases = g_bad = 0;
        CHECK(Create(&old) == &g_new && !g_bad && g_news == 1 && g_bases == 1 && !std::memcmp(&old, &same, sizeof old));
        CHECK(g_new.Table == Table && !std::memcmp(g_new.Type, texts[i], 4) && !g_new.Type[4] && !g_new.Parent && !g_new.Rest[0] && !g_new.Rest[1]);
        CHECK(!std::memcmp(g_new.Pad, before.Pad, 3) && !std::memcmp(g_new.Rest + 2, before.Rest + 2, sizeof before.Rest - 8));
        g_new = before; g_give = 0; g_news = g_bases = 0;
        CHECK(Create(&old) == 0 && !g_bad && g_news == 1 && g_bases == 0 && !std::memcmp(&g_new, &before, sizeof before));
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
SUP='''struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char SuperLayout[sizeof(Super) == 0x2C ? 1 : -1];
'''
w('00aa9600',"// Behaviour test for 0x00AA9600, the scalar deleting destructor of CChunkedFileSuperChunk. It links the row's object.\n// The sub-chunks are taken out, both blocks are freed, the base is destroyed, and with bit 0 of the flags the object is deleted after that; the object is returned.\n",
"//@T @Run@12 ??_GCChunkedFileSuperChunk@@UAEPAXI@Z\n//@T _Table ??_7CChunkedFileSuperChunk@@6B@\n//@T _BaseTable ??_7CChunkedFileChunk@@6B@\n//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseDestroy@4\n//@S ?RemoveAllSubChunks@CChunkedFileSuperChunk@@QAEXXZ @RemoveAll@4\n",
SUP+'''extern "C" Super* __fastcall Run(Super* chunk, int, unsigned int flags);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];
static Super g_chunk; static Pointer g_blocks[2][2]; static int g_frees[2], g_deletes, g_step, g_bad;
extern "C" void __fastcall RemoveAll(Super* chunk) { if (chunk != &g_chunk || g_step != 0 || chunk->Table != Table || g_frees[0] || g_frees[1]) g_bad = 1; g_step = 1; }
extern "C" void __fastcall BaseDestroy(Super* chunk) { if (chunk != &g_chunk || g_step != 1 || chunk->Table != BaseTable || g_deletes) g_bad = 1; g_step = 2; }
void operator delete(void* block) { if (block != &g_chunk || g_step != 2) g_bad = 1; ++g_deletes; }
extern "C" void __cdecl free(void* block) { for (int i = 0; i < 2; ++i) if (block == g_blocks[i]) { ++g_frees[i]; if (g_step != 1) g_bad = 1; } }
'''+CK+'''
int main()
{
    for (int blocks = 0; blocks < 4; ++blocks) for (unsigned int flags = 0; flags < 4; ++flags) {
        std::memset(&g_chunk, 0xCD, sizeof g_chunk); g_frees[0] = g_frees[1] = g_deletes = g_step = g_bad = 0;
        for (int i = 0; i < 2; ++i) { bool own = (blocks >> i & 1) != 0; g_chunk.First[i][0] = g_chunk.First[i][1] = own ? g_blocks[i] : 0; g_chunk.First[i][2] = own ? g_blocks[i] + 2 : 0; }
        g_chunk.Table = Table;
        CHECK(Run(&g_chunk, 0, flags) == &g_chunk);
        CHECK(!g_bad && g_step == 2 && g_frees[0] == (blocks & 1) && g_frees[1] == blocks >> 1 && g_deletes == int(flags & 1));
    }
    std::printf("PASS_@A\\n");
    return 0;
}
''')
w('00aa84f0',"// Behaviour test for 0x00AA84F0, CChunkedFileSuperChunk::AddSubChunk(chunk). It links the row's object.\n// The chunk gets this super chunk as its parent, and a counted reference to it goes to the end of the sub-chunks. The old block of the list is given back when it grows.\n",
"//@T @Add@12 ?AddSubChunk@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z\n",
CH+SUP+'''extern "C" void __fastcall Add(Super* super, int, const Pointer* chunk);
static char g_heap[1 << 18]; static size_t g_used; static void* g_block[4096]; static int g_live[4096], g_blocks, g_bad;
extern "C" void* __cdecl malloc(size_t size) { if (g_blocks == 4096 || g_used + size > sizeof g_heap) { std::printf("FAIL no memory\\n"); std::exit(2); } void* p = g_heap + g_used; g_used += (size + 7) & ~7u; g_block[g_blocks] = p; g_live[g_blocks++] = 1; return p; }
extern "C" void __cdecl free(void* p) { if (!p) return; for (int i = 0; i < g_blocks; ++i) if (g_block[i] == p) { if (!g_live[i]) g_bad = 1; g_live[i] = 0; return; } g_bad = 1; }
void* operator new(size_t) { g_bad = 1; return 0; }
void operator delete(void*) { g_bad = 1; }                                                 // no object is made or deleted here
static void __fastcall DeleteObject(void*) { g_bad = 1; }                                    // nobody lets go of the last reference
'''+CK+'''
int main()
{
    Super super, before; std::memset(&super, 0xCD, sizeof super); super.First[0][0] = super.First[0][1] = super.First[0][2] = super.First[1][0] = super.First[1][1] = super.First[1][2] = 0; before = super;
    int first = g_blocks;                                                                    // what the C library took before main
    static Chunk chunks[6], old[6]; static Info infos[6]; const int order[9] = { 0, 1, 2, 0, 3, 4, 5, 5, 1 }; int held[6] = { 1, 1, 1, 1, 1, 1 };
    std::memset(chunks, 0xAB, sizeof chunks); std::memcpy(old, chunks, sizeof old);
    for (int i = 0; i < 6; ++i) { Info info = { 1, DeleteObject, &chunks[i] }; infos[i] = info; }
    for (int n = 0; n < 9; ++n) {
        Pointer from = { &chunks[order[n]], &infos[order[n]] }, same = from; ++held[order[n]];
        Add(&super, 0, &from);
        CHECK(!g_bad && !std::memcmp(&from, &same, sizeof from) && super.First[@I][1] - super.First[@I][0] == n + 1 && super.First[@I][2] >= super.First[@I][1]);
        for (int i = 0; i <= n; ++i) CHECK(super.First[@I][0][i].Data == &chunks[order[i]] && super.First[@I][0][i].Count == &infos[order[i]]);
        for (int i = 0; i < 6; ++i) { CHECK(infos[i].References == (unsigned long)held[i] && chunks[i].Parent == (held[i] > 1 ? &super : old[i].Parent)); Chunk c = chunks[i]; c.Parent = old[i].Parent; CHECK(!std::memcmp(&c, &old[i], sizeof c)); }
        int live = 0; for (int i = first; i < g_blocks; ++i) live += g_live[i]; CHECK(live == 1);
        Super s = super; std::memcpy(s.First[@I], before.First[@I], sizeof s.First[@I]); CHECK(!std::memcmp(&s, &before, sizeof s));
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
'''.replace('@I','0'))
