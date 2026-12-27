// Behaviour test for 0x00502170: CWorldMap::CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile) -- development build step:
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKFILE_EDITOR_ENTRY_UPDATE
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CWADBank.h"                            // CWADBank, 0x164 bytes: its constructor and destructor are compiler-made; class table 0x012442DC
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
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }
template <class T> struct vector {                      // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector()
    {
        for (T* p = _M_start; p != _M_finish; ++p)
            p->~T();
        if (_M_start)
            free(_M_start);
    }
    unsigned long size() const { return _M_finish - _M_start; }
    T& operator[](unsigned long n) { return _M_start[n]; }
};
class CWorldMap { public: void CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile); static CWideString __fastcall GetThingFilenameFromLevelFilename(CWideString const&); };
extern bool g_WADBuildLevels, GAllowDataGeneration; bool g_WADBuildLevels, GAllowDataGeneration;
static char g_order[1024]; static int g_levels; static const void* g_world; static const void* g_wad;
static void Note(const char* s) { strcat(g_order, s); }
// The row's own stand-in for the level list asks for the end of the list here. The list starts at address 0; no stand-in below reads a string, so only the addresses count.
CWideString* ReadLevelFileList(const CWideString& world, CWideString* first, CWideString*) { CHECK(&world == g_world && first == 0); Note("list "); return first + g_levels; }
// Stand-ins.
CBankFile::CBankFile() { Instead("CBankFile::CBankFile", this); }
CBankFileAsync::CBankFileAsync() { Instead("CBankFileAsync::CBankFileAsync", this); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) : PStringData(0) { }
static const char* g_words; static void* g_text; CCharString::CCharString(const char* text, long length) { CHECK(length == -1); g_words = text; g_text = this; }
CWideString::CWideString(const CWideString& other) : PStringData(0) { sprintf(g_order + strlen(g_order), "copy%d ", (int)(&other - (CWideString*)0)); }
CWideString::CWideString() : PStringData(0) { }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBankFileAsync::~CBankFileAsync() { Whole("CBankFileAsync::~CBankFileAsync", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { }
CWideString::~CWideString() { }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
void CWADBank::AddFile(const CWideString&) { Note("add "); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
void CBankFile::BeginUpdateEntries() { Note("begin "); }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Note("close "); }
void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text, float progress, bool a, bool b) { CHECK((void*)&text == g_text && progress == -1.0f && !a && !b); Note("["); Note(g_words); Note("] "); }
void CBankFile::EndUpdateEntries() { Note("end "); }
unsigned long CWADBank::GetDataFormatVersion() { Log("CWADBank::GetDataFormatVersion", this); return 0; }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
long __fastcall CAFile::GetSafeSectorSize() { return 0x800; }
CWideString __fastcall CWorldMap::GetThingFilenameFromLevelFilename(const CWideString& level) { sprintf(g_order + strlen(g_order), "thing%d ", (int)(&level - (CWideString*)0)); return CWideString(); }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFileAsync::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
void CBankFileAsync::OpenFileReadWrite(const CWideString& name, unsigned long flags, unsigned long alignment) { CHECK((void*)&name == (void*)g_wad && flags == 0 && alignment == 0x800); Note("open "); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
bool CBankFileAsync::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFileAsync::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFileAsync::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenReadWrite", this); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static void Run(int levels, const char* expected)
{
    Memory(0); g_levels = levels; g_order[0] = 0; ((CWorldMap*)g_blob)->CreateWorldLevelWad(*(const CWideString*)g_world, *(const CWideString*)g_wad);
    if (strcmp(g_order, expected)) { ++g_fails; printf("%d levels: ran      %s\n   expected %s\n", levels, g_order, expected); }
}
static void Test()
{
    g_world = g_blob; g_wad = g_blob + 16;
    GAllowDataGeneration = false; g_WADBuildLevels = true; Run(3, ""); GAllowDataGeneration = true; g_WADBuildLevels = false; Run(3, "");   // both switches are needed
    g_WADBuildLevels = true;
    Run(0, "list [Opening WAD bank] open begin end close "); Run(1, "list [Opening WAD bank] open begin end close ");     // level 0 is not a real one
    Run(3, "list [Opening WAD bank] open begin [Updating WAD bank entries] copy1 add thing1 add [Updating WAD bank entries] copy2 add thing2 add end close ");
}

int main()
{
    Test();
    printf(g_fails ? "00502170_TEST FAIL\n" : "00502170_TEST PASS\n");
    return g_fails ? 1 : 0;
}
