// Behaviour test for 0x00AC6290: C3DMeshFileEngineMaterialChunk's deleting destructor -- calls the compiler's destructor 0x00A9D270, then frees the memory
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR   // the class's own destructor 0x00A9D270 has the map's release expanded, and the deleting destructor 0x00AC6290 calls it
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#include "fable_string.h"
#include "engine/C3DMeshFileEngineMaterialChunk.h"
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
static void Note(const char* s) { if (!g_quiet) strcat(g_log, s); }
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
struct Pointee { void** table; unsigned long owners; void Gone(); };                // a counted object: slot 1 ends it
void Pointee::Gone() { strcat(g_log, "Gone "); }
static void* g_pointeeTable[2];
static Pointee* Owned(unsigned long owners) { static Pointee p; union { void* at; void (Pointee::*call)(); } u; u.call = &Pointee::Gone; g_pointeeTable[1] = u.at; p.table = g_pointeeTable; p.owners = owners; return &p; }
static int g_strings;
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++g_strings; }
CCharString::CCharString() : PStringData(0) { ++g_strings; }
CChunkedFileChunk::CChunkedFileChunk(const char* type) { strcpy((char*)this + 4, type); sprintf(g_log + strlen(g_log), "Chunk(%s) ", type); }
CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* type) : CChunkedFileChunk(type) { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CCharString::~CCharString() { --g_strings; Note("Text "); }
CChunkedFileChunk::~CChunkedFileChunk() { Note("End "); }
CChunkedFileSuperChunk::~CChunkedFileSuperChunk() { Note("Super"); }
const CCharString& CCharString::operator=(const CCharString& other) { PStringData = other.PStringData; return *this; }
CChunkedFileChunk * C3DMeshFileEngineMaterialChunk::CreateNewInstance() const { Log("C3DMeshFileEngineMaterialChunk::CreateNewInstance", this); return 0; }
CChunkedFileSuperChunk * CChunkedFileChunk::GetAsSuperChunk() { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk const * CChunkedFileChunk::GetAsSuperChunk() const { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk * CChunkedFileSuperChunk::GetAsSuperChunk() { Log("CChunkedFileSuperChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk const * CChunkedFileSuperChunk::GetAsSuperChunk() const { Log("CChunkedFileSuperChunk::GetAsSuperChunk", this); return 0; }
CCharString const C3DMeshFileEngineMaterialChunk::GetChunkDescription() const { Log("C3DMeshFileEngineMaterialChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkDescription() const { Log("CChunkedFileChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const C3DMeshFileEngineMaterialChunk::GetChunkInfo() const { Log("C3DMeshFileEngineMaterialChunk::GetChunkInfo", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkInfo() const { Log("CChunkedFileChunk::GetChunkInfo", this); return *(const CCharString const*)g_blob; }
CChunkedFileChunk * CChunkedFileChunk::InitNewInstance(CChunkedFileChunk *) const { Log("CChunkedFileChunk::InitNewInstance", this); return 0; }
CChunkedFileChunk * CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk *) const { Log("CChunkedFileSuperChunk::InitNewInstance", this); return 0; }
int CChunkedFileChunk::IsSuperChunk() const { Log("CChunkedFileChunk::IsSuperChunk", this); return 0; }
int CChunkedFileSuperChunk::IsSuperChunk() const { Log("CChunkedFileSuperChunk::IsSuperChunk", this); return 0; }
int CChunkedFileChunk::IsUnknownType() const { Log("CChunkedFileChunk::IsUnknownType", this); return 0; }
void C3DMeshFileEngineMaterialChunk::ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) { Log("C3DMeshFileEngineMaterialChunk::ReadFromFile", this); }
void CChunkedFileSuperChunk::ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) { Log("CChunkedFileSuperChunk::ReadFromFile", this); }
void C3DMeshFileEngineMaterialChunk::WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const { Log("C3DMeshFileEngineMaterialChunk::WriteToFile", this); }
void CChunkedFileSuperChunk::WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const { Log("CChunkedFileSuperChunk::WriteToFile", this); }

static const Slot g_table0[] = {                       // class table 0x0129EFC8 of Fable.exe
    { 1, 1, "C3DMeshFileEngineMaterialChunk::GetChunkDescription" },
    { 2, 1, "C3DMeshFileEngineMaterialChunk::GetChunkInfo" },
    { 3, 0, "CChunkedFileSuperChunk::IsSuperChunk" },
    { 4, 0, "CChunkedFileChunk::IsUnknownType" },
    { 5, 0, "CChunkedFileSuperChunk::GetAsSuperChunk" },
    { 6, 0, "CChunkedFileSuperChunk::GetAsSuperChunk" },
    { 7, 3, "C3DMeshFileEngineMaterialChunk::ReadFromFile" },
    { 8, 2, "C3DMeshFileEngineMaterialChunk::WriteToFile" },
    { 9, 0, "C3DMeshFileEngineMaterialChunk::CreateNewInstance" },
    { 10, 1, "CChunkedFileSuperChunk::InitNewInstance" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); g_strings = 0; new (memory) C3DMeshFileEngineMaterialChunk; int i;      // 0x00AC56F0
    EXPECT("Chunk(EMTL) "); CHECK(g_strings == 1 && At<void*>(memory, 0x30) == 0);
    for (i = 0x2c; i < 0x54; i += 4) CHECK(At<unsigned long>(memory, i) == 0);
    void** table = *(void***)memory;
    for (unsigned long owners = 0; owners < 3; ++owners) {                         // 0x00AC6290: no map names, the last owner, one of two
        memory = Memory(0); *(void***)memory = table; Pointee* names = owners ? Owned(owners) : 0; At<void*>(memory, 0x34) = names;
        CHECK((((Any*)memory)->*SlotOf(table, 0))(owners == 1) == memory);
        if (owners == 1) EXPECT("Gone Text SuperEnd delete "); else EXPECT("Text SuperEnd ");
        if (names) CHECK(names->owners == owners - 1); CHECK(At<void*>(memory, 0x34) == 0);
    }
    *(void***)memory = table; CheckTable(memory, g_table0);
}

int main()
{
    Test();
    printf(g_fails ? "00ac6290_TEST FAIL\n" : "CLandscapeBackgroundPatch_00ac6290_TEST PASS\n");
    return g_fails ? 1 : 0;
}
