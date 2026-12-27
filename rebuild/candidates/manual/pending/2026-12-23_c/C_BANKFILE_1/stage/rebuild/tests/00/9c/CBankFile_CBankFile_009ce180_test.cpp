// Behaviour test for 0x009CE180: CBankFile::~CBankFile() -- closes the bank, then destroys the members and the base class
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected calls and values were read from Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CHECKSUM_ENTRY_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CPACKEDUINTARRAY_DTOR
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_SYMBOLINDICES
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_CLOSEENTRIES
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#define FABLE_RETAIL_CBANKFILE_SYMBOL_TREE_SIZE_BODY
#include "fable_string.h"
#include "engine/CBankFile.h"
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
// Stand-ins.
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CWideString::CWideString() : PStringData(0) { if ((char*)this != g_obj + 0xf8) Log("CWideString::CWideString", this); }   // +0xF8 belongs to the checksum cache, a stand-in here
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CChecksumCacheFile::~CChecksumCacheFile() { Log("CChecksumCacheFile::~CChecksumCacheFile", this); }
CPackedUIntArray::~CPackedUIntArray() { Log("CPackedUIntArray::~CPackedUIntArray", this); }
CWideString::~CWideString() { if ((char*)this != g_obj + 0xf8) Log("CWideString::~CWideString", this); }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFile::CloseEntries() { Log("CBankFile::CloseEntries", this); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CBankFile::Update() { Log("CBankFile::Update", this); }
template<> void std::_Rb_tree<CCharString, std::pair<CCharString const, unsigned long>, std::_Select1st<std::pair<CCharString const, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >::_M_erase(std::_Rb_tree_node<std::pair<CCharString const, unsigned long> > *) { Log("std::_Rb_tree<CCharString, std::pair<CCharString const, unsigned long>, std::_Select1st<std::pair<CCharString const, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, unsigned long> > >::_M_erase", this); }
struct CChecksumEntryAccess { typedef std::pair<const CWideString, CChecksumCacheFile::CEntry> Value; };
template<> void std::_Rb_tree<CWideString, CChecksumEntryAccess::Value, std::_Select1st<CChecksumEntryAccess::Value>, std::less<CWideString>, std::allocator<CChecksumEntryAccess::Value> >::_M_erase(std::_Rb_tree_node<CChecksumEntryAccess::Value>*) { }

static void Test()
{
    char* memory = Memory(0); ((CBankFile*)memory)->CBankFile::~CBankFile();
    EXPECT("CBankFile::CloseEntries0 CChecksumCacheFile::~CChecksumCacheFilef8 CCharString::~CCharStringf0 CCharString::~CCharString88 CWideString::~CWideString84 CPackedUIntArray::~CPackedUIntArray68 CPackedUIntArray::~CPackedUIntArray58 CPackedUIntArray::~CPackedUIntArray48 CPackedUIntArray::~CPackedUIntArray38 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    memory = Memory(0); At<void*>(memory, 0x80) = Info(1);
    ((CBankFile*)memory)->CBankFile::~CBankFile();
    EXPECT("CBankFile::CloseEntries0 CChecksumCacheFile::~CChecksumCacheFilef8 CCharString::~CCharStringf0 CCharString::~CCharString88 CWideString::~CWideString84 Release delete CPackedUIntArray::~CPackedUIntArray68 CPackedUIntArray::~CPackedUIntArray58 CPackedUIntArray::~CPackedUIntArray48 CPackedUIntArray::~CPackedUIntArray38 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    CHECK(At<unsigned long>(memory, 0x80) == 0);
    void* info[1]; memory = Memory(0); At<void*>(memory, 0x80) = Info(2); info[0] = At<void*>(memory, 0x80);
    ((CBankFile*)memory)->CBankFile::~CBankFile();
    EXPECT("CBankFile::CloseEntries0 CChecksumCacheFile::~CChecksumCacheFilef8 CCharString::~CCharStringf0 CCharString::~CCharString88 CWideString::~CWideString84 CPackedUIntArray::~CPackedUIntArray68 CPackedUIntArray::~CPackedUIntArray58 CPackedUIntArray::~CPackedUIntArray48 CPackedUIntArray::~CPackedUIntArray38 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    for (int i = 0; i < 1; ++i) CHECK(*(long*)info[i] == 1);      // another owner is left
}

int main()
{
    Test();
    printf(g_fails ? "009ce180_TEST FAIL\n" : "009ce180_TEST PASS\n");
    return g_fails ? 1 : 0;
}
