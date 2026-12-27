// Behaviour test for 0x00A5F3A0: CStreamingFontDataBank::~CStreamingFontDataBank() -- closes the fonts, then the members and the bank file go
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected calls and values were read from Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"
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
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBankFileAsync::~CBankFileAsync() { Whole("CBankFileAsync::~CBankFileAsync", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
unsigned long CStreamingFontDataBank::AdjustUpdateEntries() { Log("CStreamingFontDataBank::AdjustUpdateEntries", this); return 0; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Log("CBankFileAsync::Close", this); }
void CStreamingFontDataBank::Close() { Log("CStreamingFontDataBank::Close", this); }
void CStreamingFontDataBank::CloseFonts() { Log("CStreamingFontDataBank::CloseFonts", this); }
unsigned long CStreamingFontDataBank::GetDataFormatVersion() { Log("CStreamingFontDataBank::GetDataFormatVersion", this); return 0; }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CCharString CStreamingFontDataBank::GetEnumerationType(unsigned long) const { Log("CStreamingFontDataBank::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
CDateAndTime CStreamingFontDataBank::GetLastModifiedTime(CCharString const &) { Log("CStreamingFontDataBank::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CStreamingFontDataBank::IsDiskFile(unsigned long, unsigned long) { Log("CStreamingFontDataBank::IsDiskFile", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CStreamingFontDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CStreamingFontDataBank::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CStreamingFontDataBank::NotifyEntryRemoved(unsigned long) { Log("CStreamingFontDataBank::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFileAsync::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
void CBankFileAsync::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenFileReadWrite", this); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
bool CBankFileAsync::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFileAsync::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFileAsync::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenReadWrite", this); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CStreamingFontDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CStreamingFontDataBank::PrepareDataForInclusion", this); }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static void Test()
{
    char* memory = Memory(0); ((CStreamingFontDataBank*)memory)->CStreamingFontDataBank::~CStreamingFontDataBank();
    EXPECT("CStreamingFontDataBank::CloseFonts0 CCharString::~CCharString184 CBankFileAsync::~CBankFileAsync0 ");
    memory = Memory(0); At<void*>(memory, 0x18c) = Info(1);
    ((CStreamingFontDataBank*)memory)->CStreamingFontDataBank::~CStreamingFontDataBank();
    EXPECT("CStreamingFontDataBank::CloseFonts0 Release delete CCharString::~CCharString184 CBankFileAsync::~CBankFileAsync0 ");
    CHECK(At<unsigned long>(memory, 0x18c) == 0);
    void* info[1]; memory = Memory(0); At<void*>(memory, 0x18c) = Info(2); info[0] = At<void*>(memory, 0x18c);
    ((CStreamingFontDataBank*)memory)->CStreamingFontDataBank::~CStreamingFontDataBank();
    EXPECT("CStreamingFontDataBank::CloseFonts0 CCharString::~CCharString184 CBankFileAsync::~CBankFileAsync0 ");
    for (int i = 0; i < 1; ++i) CHECK(*(long*)info[i] == 1);      // another owner is left
}

int main()
{
    Test();
    printf(g_fails ? "00a5f3a0_TEST FAIL\n" : "00a5f3a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
