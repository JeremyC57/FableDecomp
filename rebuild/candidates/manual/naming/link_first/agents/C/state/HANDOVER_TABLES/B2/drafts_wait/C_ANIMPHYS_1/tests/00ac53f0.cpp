// Behaviour test for 0x00AC53F0: C3DMeshFileEngineMaterialChunk::C3DMeshFileEngineMaterialChunk(const C3DMeshFileMaterialChunk&) -- build the engine material from a
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR   // the class's own destructor 0x00A9D270 has the map's release expanded, and the deleting destructor 0x00AC6290 calls it
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK_FROM_MATERIAL
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMATERIALEXTCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALEXTCHUNK_METHODS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DMeshFileEngineMaterialChunk.h"
#include "engine/C3DMeshFileMaterialChunk.h"
#include "engine/C3DMeshFileMapChunk.h"
#include "engine/C3DMeshFileMaterialExtChunk.h"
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
static int g_strings; static const void* g_material; static int g_next; static int g_count; static int g_types[8]; static bool g_extended; static int g_releases;
struct Block { const char* text; unsigned long length; unsigned long a, b; long owners; };
static Block g_names[8] = { { "0", 5 }, { "1", 5 }, { "2", 5 }, { "3", 5 }, { "4", 5 }, { "5", 5 }, { "6", 5 }, { "7", 5 } }; static Block g_empty = { "", 0 };
static char g_maps[8][0x3c]; static void* g_info[8];
static bool g_blank;                                                             // the maps have an empty name
static void* Map(int i) { At<int>(g_maps[i], 0x2c) = g_types[i]; At<void*>(g_maps[i], 0x34) = g_blank ? &g_empty : &g_names[i]; return g_maps[i]; }
static bool g_two;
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
C3DMeshFileEngineMaterialChunk::CMapFilenames::~CMapFilenames() { Log("C3DMeshFileEngineMaterialChunk::CMapFilenames::~CMapFilenames", this); }
const CCharString& CCharString::operator=(const CCharString& other) { PStringData = other.PStringData; return *this; }
CChunkedFileChunk * C3DMeshFileEngineMaterialChunk::CreateNewInstance() const { Log("C3DMeshFileEngineMaterialChunk::CreateNewInstance", this); return 0; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindFirstMap() const
{
    CHECK((void*)this == g_material); g_next = 0; CCountedPointer<const C3DMeshFileMapChunk> map; if (g_next < g_count) { map.Data = (const C3DMeshFileMapChunk*)Map(g_next++); map.Info = (CCPPointerInfo*)Info(1); ++g_releases; } return map;
}
CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& last) const
{
    CHECK((void*)this == g_material); CHECK((void*)last.Data == (void*)g_maps[g_next - 1]); CCountedPointer<const C3DMeshFileMapChunk> map; if (g_next < g_count) { map.Data = (const C3DMeshFileMapChunk*)Map(g_next++); map.Info = (CCPPointerInfo*)Info(1); ++g_releases; } return map;
}
CChunkedFileSuperChunk * CChunkedFileChunk::GetAsSuperChunk() { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk const * CChunkedFileChunk::GetAsSuperChunk() const { Log("CChunkedFileChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk * CChunkedFileSuperChunk::GetAsSuperChunk() { Log("CChunkedFileSuperChunk::GetAsSuperChunk", this); return 0; }
CChunkedFileSuperChunk const * CChunkedFileSuperChunk::GetAsSuperChunk() const { Log("CChunkedFileSuperChunk::GetAsSuperChunk", this); return 0; }
CCharString const C3DMeshFileEngineMaterialChunk::GetChunkDescription() const { Log("C3DMeshFileEngineMaterialChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkDescription() const { Log("CChunkedFileChunk::GetChunkDescription", this); return *(const CCharString const*)g_blob; }
CCharString const C3DMeshFileEngineMaterialChunk::GetChunkInfo() const { Log("C3DMeshFileEngineMaterialChunk::GetChunkInfo", this); return *(const CCharString const*)g_blob; }
CCharString const CChunkedFileChunk::GetChunkInfo() const { Log("CChunkedFileChunk::GetChunkInfo", this); return *(const CCharString const*)g_blob; }
CCountedPointer<const C3DMeshFileMaterialExtChunk> C3DMeshFileMaterialChunk::GetExtendedProperties() const { CHECK(g_extended); CCountedPointer<const C3DMeshFileMaterialExtChunk> p; p.Data = (const C3DMeshFileMaterialExtChunk*)g_blob; p.Info = (CCPPointerInfo*)Info(1); ++g_releases; return p; }
unsigned long C3DMeshFileMaterialExtChunk::GetSelfIllumination() const { CHECK((void*)this == (void*)g_blob); return 77; }
bool C3DMeshFileMaterialChunk::HasExtendedProperties() const { CHECK((void*)this == g_material); return g_extended; }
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
struct Names { void** table; unsigned long owners; void* diffuse; void* bump; void* reflection; void* illumination; };
static Names* Run(const char* types, bool blank, bool extended, unsigned long flags, bool transparent)
{
    static char material[0x80]; static Block name = { "stone", 5 }; g_material = material; g_count = (int)strlen(types); g_blank = blank; g_extended = extended; g_releases = 0; int i;
    for (i = 0; i < g_count; ++i) g_types[i] = types[i] == '-' ? -1 : types[i] - '0';
    At<long>(material, 0x2c) = 9; g_two = !g_two; At<bool>(material, 0x30) = g_two; At<void*>(material, 0x4c) = &name;
    char* memory = Memory(0xAB); new (memory) C3DMeshFileEngineMaterialChunk(*(const C3DMeshFileMaterialChunk*)material);
    int released = 0; for (char* p = g_log; (p = strstr(p, "Release ")) != 0; ++p) ++released; CHECK(released == g_releases);   // every map and the extra chunk are let go
    g_log[0] = 0; CheckTable(memory, g_table0);
    CHECK(At<long>(memory, 0x2c) == 9 && At<void*>(memory, 0x30) == &name && At<bool>(memory, 0x50) == g_two && At<unsigned long>(memory, 0x4c) == (extended ? 77u : 0u));
    for (i = 0x38; i < 0x48; i += 4) CHECK(At<unsigned long>(memory, i) == 0);
    if (At<unsigned long>(memory, 0x48) != flags) { ++g_fails; printf("maps %s: flags %lu, expected %lu\n", types, At<unsigned long>(memory, 0x48), flags); }
    CHECK(At<bool>(memory, 0x51) == transparent && !At<bool>(memory, 0x52) && !At<bool>(memory, 0x53));
    Names* names = At<Names*>(memory, 0x34); CHECK(names && names->owners == 1); return names;
}
static void Test()                                                               // 0x00AC53F0, and 0x00AC5260 for the flags
{
    Names* n = Run("", false, false, 0, false); CHECK(!n->diffuse && !n->bump && !n->reflection && !n->illumination);
    n = Run("1", false, true, 1, false); CHECK(n->diffuse == &g_names[0]);
    n = Run("-", false, false, 1, false); CHECK(n->diffuse == &g_names[0]);        // type -1 is a diffuse map too
    n = Run("8", false, false, 2, false); CHECK(n->bump == &g_names[0]);
    n = Run("9", false, false, 4, false); CHECK(n->reflection == &g_names[0]);
    n = Run("5", false, false, 8, false); CHECK(n->illumination == &g_names[0]);
    n = Run("6", false, false, 0, true); CHECK(!n->diffuse && !n->bump && !n->reflection && !n->illumination);
    n = Run("2347", false, false, 0, false); CHECK(!n->diffuse && !n->bump && !n->reflection && !n->illumination);     // other maps are passed over
    n = Run("61895", false, true, 15, true); CHECK(n->diffuse == &g_names[1] && n->bump == &g_names[2] && n->reflection == &g_names[3] && n->illumination == &g_names[4]);
    n = Run("1895", true, false, 0, false); CHECK(n->diffuse == &g_empty);         // empty names set no flag
}

int main()
{
    Test();
    printf(g_fails ? "00ac53f0_TEST FAIL\n" : "00ac53f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
