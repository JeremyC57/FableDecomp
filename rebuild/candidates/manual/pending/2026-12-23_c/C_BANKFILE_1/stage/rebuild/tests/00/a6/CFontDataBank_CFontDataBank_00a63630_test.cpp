// Behaviour test for 0x00A63630: CFontDataBank::CFontDataBank() and ~CFontDataBank() -- a font bank without a file; the destructor closes the fonts, then the members and the bank file go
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
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CFONTDATABANK
#include "fable_string.h"
#include "engine/CFontDataBank.h"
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
// Stand-ins.
CBankFile::CBankFile() { Instead("CBankFile::CBankFile", this); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CCharString::CCharString() : PStringData(0) { Log("CCharString::CCharString", this); }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CCharString const & CCharString::operator=(char const *) { Log("CCharString::operator=", this); return *(CCharString const*)g_blob; }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CFontDataBank::Close() { Log("CFontDataBank::Close", this); }
void CFontDataBank::CloseFonts() { Log("CFontDataBank::CloseFonts", this); }
unsigned long CFontBankStateBlock::CreateCRC() { Log("CFontBankStateBlock::CreateCRC", this); return 0; }
unsigned long CFontDataBank::GetDataFormatVersion() { Log("CFontDataBank::GetDataFormatVersion", this); return 0; }
void CFontBankStateBlock::GetDefault(CBankStateBlock &) { Log("CFontBankStateBlock::GetDefault", this); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CCharString CFontDataBank::GetEnumerationType(unsigned long) const { Log("CFontDataBank::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
CDateAndTime CFontDataBank::GetLastModifiedTime(CCharString const &) { Log("CFontDataBank::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CFontDataBank::IsDiskFile(unsigned long, unsigned long) { Log("CFontDataBank::IsDiskFile", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CFontDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CFontDataBank::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CFontDataBank::NotifyEntryRemoved(unsigned long) { Log("CFontDataBank::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CFontDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CFontDataBank::PrepareDataForInclusion", this); }
void CFontBankStateBlock::Set(CBankStateBlock const *) { Log("CFontBankStateBlock::Set", this); }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static const Slot g_table0[] = {                       // class table 0x0129DA84 of Fable.exe
    { 1, 2, "CBankFile::OpenReadOnly" },
    { 2, 3, "CBankFile::OpenReadWrite" },
    { 3, 2, "CBankFile::OpenFileReadOnly" },
    { 4, 3, "CBankFile::OpenFileReadWrite" },
    { 5, 0, "CFontDataBank::Close" },
    { 6, 5, "CBankFile::AddEntryMultipleFiles" },
    { 7, 0, "CBankFile::Update" },
    { 8, 0, "CFontDataBank::GetDataFormatVersion" },
    { 9, 0, "CBankFile::AdjustUpdateEntries" },
    { 10, 2, "CBankFile::NotifyBankSize" },
    { 11, 0, "CBankFile::NotifyBankOpened" },
    { 12, 3, "CFontDataBank::NotifyEntryAdded" },
    { 13, 3, "CBankFile::NotifyEntryUpdated" },
    { 14, 1, "CFontDataBank::NotifyEntryRemoved" },
    { 15, 0, "CBankFile::NotifyPostEntriesLoaded" },
    { 16, 7, "CFontDataBank::PrepareDataForInclusion" },
    { 17, 2, "CFontDataBank::IsDiskFile" },
    { 18, 2, "CFontDataBank::GetLastModifiedTime" },
    { 19, 2, "CFontDataBank::GetEnumerationType" },
    { 0, 0, 0 } };
static const Slot g_table1[] = {                       // class table 0x0129DA5C of Fable.exe
    { 1, 1, "CFontBankStateBlock::GetDefault" },
    { 2, 0, "CFontBankStateBlock::CreateCRC" },
    { 3, 1, "CFontBankStateBlock::Set" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB);
    CFontDataBank* object = (CFontDataBank*)memory; object->CFontDataBank::CFontDataBank();
    EXPECT("CBankFile::CBankFile0 CCharString::CCharString12c CCharString::operator=12c ");
    CHECK(At<unsigned long>(memory, 0x120) == 0);
    CHECK(At<unsigned long>(memory, 0x124) == 0);
    CHECK(At<unsigned long>(memory, 0x128) == 0);
    CheckTable(memory + 0x0, g_table0);
    CheckTable(memory + 0x110, g_table1);
    // Slot 0, the deleting destructor: on a cleared object with the same class table, first without and then with the free of the memory.
    void** table = *(void***)memory; union { void* at; void* (Any::*call)(unsigned int); } slot; slot.at = table[0];
    for (unsigned int flag = 0; flag < 2; ++flag) {
        memory = Memory(0); *(void***)memory = table;
        CHECK((((Any*)memory)->*slot.call)(flag) == memory);
        if (flag) EXPECT("CFontDataBank::CloseFonts0 CCharString::~CCharString12c CBankFile::~CBankFile0 delete "); else EXPECT("CFontDataBank::CloseFonts0 CCharString::~CCharString12c CBankFile::~CBankFile0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a63630_TEST FAIL\n" : "00a63630_TEST PASS\n");
    return g_fails ? 1 : 0;
}
