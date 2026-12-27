// Behaviour test for 0x00AA4990: C3DAnimFileXAllocationSizeChunk::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~C3DAnimFileXAllocationSizeChunk, then operator
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILEXSEQUENCECHUNK
#define FABLE_RETAIL_C3DANIMFILEXALLOCATIONSIZECHUNK
#define FABLE_RETAIL_C3DANIMFILEX_CHUNK_CTORS
#include "engine/CCountedPointer.h"
#include "engine/C3DAnimFileXSequenceChunk.h"
#include "engine/C3DAnimFileXAllocationSizeChunk.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
class C3DAnimFileLoader {                                                  // as engine/C3DAnimFileLoader.h, without its members
public:
    C3DAnimFileLoader(); virtual ~C3DAnimFileLoader();
    CCountedPointer<CChunkedFileChunk> RegisterObjectSubChunkType(const CChunkedFileChunk&); CCountedPointer<CChunkedFileChunk> RegisterHelpersSubChunkType(const CChunkedFileChunk&);
    CCountedPointer<CChunkedFileChunk> RegisterMovementVectorSubChunkType(const CChunkedFileChunk&); char Members[0x58];
};
class C3DAnimFileXLoader : public C3DAnimFileLoader { public: C3DAnimFileXLoader(); virtual ~C3DAnimFileXLoader(); };
static void Note(const char* s) { if (!g_quiet) strcat(g_log, s); }
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static void** g_sampleTable[2]; static CChunkedFileChunk* g_new;
// Stand-ins.
C3DAnimFileLoader::C3DAnimFileLoader() { }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CChunkedFileChunk::CChunkedFileChunk(const char* type) { strcpy((char*)this + 4, type); sprintf(g_log + strlen(g_log), "Chunk(%s) ", type); }
C3DAnimFileLoader::~C3DAnimFileLoader() { }
C3DAnimFileXLoader::~C3DAnimFileXLoader() { Log("C3DAnimFileXLoader::~C3DAnimFileXLoader", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CChunkedFileChunk::~CChunkedFileChunk() { Note("End "); }
CChunkedFileChunk * C3DAnimFileXAllocationSizeChunk::CreateNewInstance() const { Log("C3DAnimFileXAllocationSizeChunk::CreateNewInstance", this); return 0; }
CChunkedFileSuperChunk * CChunkedFileChunk::GetAsSuperChunk() { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk const * CChunkedFileChunk::GetAsSuperChunk() const { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CCharString const C3DAnimFileXAllocationSizeChunk::GetChunkDescription() const { Log("C3DAnimFileXAllocationSizeChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const C3DAnimFileXSequenceChunk::GetChunkDescription() const { Log("C3DAnimFileXSequenceChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkDescription() const { Log("CChunkedFileChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkInfo() const { Log("CChunkedFileChunk::GetChunkInfo", this); return *(const CCharString const*)g_blob; }
CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk* chunk) const { g_last = "CChunkedFileChunk::InitNewInstance"; Note("Init "); g_new = chunk; return chunk; }
int CChunkedFileChunk::IsSuperChunk() const { Log("CChunkedFileChunk::IsSuperChunk", this); return 0; }
int CChunkedFileChunk::IsUnknownType() const { Log("CChunkedFileChunk::IsUnknownType", this); return 0; }
void C3DAnimFileXAllocationSizeChunk::ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) { Log("C3DAnimFileXAllocationSizeChunk::ReadFromFile", this); }
void C3DAnimFileXSequenceChunk::ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) { Log("C3DAnimFileXSequenceChunk::ReadFromFile", this); }
void C3DAnimFileXAllocationSizeChunk::WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const { Log("C3DAnimFileXAllocationSizeChunk::WriteToFile", this); }
void C3DAnimFileXSequenceChunk::WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const { Log("C3DAnimFileXSequenceChunk::WriteToFile", this); }

static const Slot g_xseq[] = {                       // class table 0x0129E194 of Fable.exe
    { 1, 1, "C3DAnimFileXSequenceChunk::GetChunkDescription" },
    { 2, 1, "CChunkedFileChunk::GetChunkInfo" },
    { 3, 0, "CChunkedFileChunk::IsSuperChunk" },
    { 4, 0, "CChunkedFileChunk::IsUnknownType" },
    { 5, 0, "CChunkedFileChunk::GetAsSuperChunk" },
    { 6, 0, "CChunkedFileChunk::GetAsSuperChunk" },
    { 7, 3, "C3DAnimFileXSequenceChunk::ReadFromFile" },
    { 8, 2, "C3DAnimFileXSequenceChunk::WriteToFile" },
    { 10, 1, "CChunkedFileChunk::InitNewInstance" },
    { 0, 0, 0 } };
static const Slot g_xalo[] = {                       // class table 0x0129E144 of Fable.exe
    { 1, 1, "C3DAnimFileXAllocationSizeChunk::GetChunkDescription" },
    { 2, 1, "CChunkedFileChunk::GetChunkInfo" },
    { 3, 0, "CChunkedFileChunk::IsSuperChunk" },
    { 4, 0, "CChunkedFileChunk::IsUnknownType" },
    { 5, 0, "CChunkedFileChunk::GetAsSuperChunk" },
    { 6, 0, "CChunkedFileChunk::GetAsSuperChunk" },
    { 7, 3, "C3DAnimFileXAllocationSizeChunk::ReadFromFile" },
    { 8, 2, "C3DAnimFileXAllocationSizeChunk::WriteToFile" },
    { 9, 0, "C3DAnimFileXAllocationSizeChunk::CreateNewInstance" },
    { 10, 1, "CChunkedFileChunk::InitNewInstance" },
    { 0, 0, 0 } };
CCountedPointer<CChunkedFileChunk> C3DAnimFileLoader::RegisterObjectSubChunkType(const CChunkedFileChunk& sample)
{
    CHECK((char*)this == g_obj); Note("Object "); CHECK(strcmp((const char*)&sample + 4, "XSEQ") == 0); g_sampleTable[0] = *(void***)&sample;
    char log[4096]; strcpy(log, g_log); CheckTable((void*)&sample, g_xseq); strcpy(g_log, log);
    CCountedPointer<CChunkedFileChunk> result; result.Data = (CChunkedFileChunk*)g_blob; result.Info = (CCPPointerInfo*)Info(1); return result;
}
CCountedPointer<CChunkedFileChunk> C3DAnimFileLoader::RegisterMovementVectorSubChunkType(const CChunkedFileChunk& sample)
{
    CHECK((char*)this == g_obj); Note("Movement "); CHECK(strcmp((const char*)&sample + 4, "XSEQ") == 0); g_sampleTable[0] = *(void***)&sample;
    char log[4096]; strcpy(log, g_log); CheckTable((void*)&sample, g_xseq); strcpy(g_log, log);
    CCountedPointer<CChunkedFileChunk> result; result.Data = (CChunkedFileChunk*)g_blob; result.Info = (CCPPointerInfo*)Info(1); return result;
}
CCountedPointer<CChunkedFileChunk> C3DAnimFileLoader::RegisterHelpersSubChunkType(const CChunkedFileChunk& sample)
{
    CHECK((char*)this == g_obj); Note("Helpers "); CHECK(strcmp((const char*)&sample + 4, "XALO") == 0); g_sampleTable[1] = *(void***)&sample;
    char log[4096]; strcpy(log, g_log); CheckTable((void*)&sample, g_xalo); strcpy(g_log, log);
    CCountedPointer<CChunkedFileChunk> result; result.Data = (CChunkedFileChunk*)g_blob; result.Info = (CCPPointerInfo*)Info(1); return result;
}
static void Test()
{
    char* memory = Memory(0xAB); new (memory) C3DAnimFileXLoader;                 // 0x00AA4710
    EXPECT("Chunk(XSEQ) Object Release delete End Chunk(XSEQ) Movement Release delete End Chunk(XALO) Helpers Release delete End ");
    void** xseq = g_sampleTable[0]; memory = Memory(0); *(void***)memory = xseq;
    union { void* at; CChunkedFileChunk* (Any::*call)(); } create; create.at = xseq[9];                  // 0x00AA46B0
    CChunkedFileChunk* made = (((Any*)memory)->*create.call)(); EXPECT("Chunk(XSEQ) Init ");
    CHECK(made == g_new && *(void***)made == xseq && At<void*>(made, 0x10) == 0 && At<void*>(made, 0x14) == 0 && At<void*>(made, 0x18) == 0);
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00AA49F0: with and without data
        memory = Memory(0); *(void***)memory = xseq; if (flag) { At<char*>(memory, 0x10) = (char*)malloc(8); At<char*>(memory, 0x14) = At<char*>(memory, 0x18) = At<char*>(memory, 0x10) + 8; }
        CHECK((((Any*)memory)->*SlotOf(xseq, 0))(flag) == memory); if (flag) EXPECT("End delete "); else EXPECT("End ");
    }
    void** xalo = g_sampleTable[1];
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00AA4990: the compiler's own destructor of the class adds nothing
        memory = Memory(0); *(void***)memory = xalo;
        CHECK((((Any*)memory)->*SlotOf(xalo, 0))(flag) == memory); if (flag) EXPECT("End delete "); else EXPECT("End ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00aa4990_TEST FAIL\n" : "CLandscapeBackgroundPatch_00aa4990_TEST PASS\n");
    return g_fails ? 1 : 0;
}
