// Behaviour test for 0x009CB730: NGameText::CDataBank::`vector deleting destructor'(unsigned int), adjusted by 0x164 -- entry of the CResourceBank part of the class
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED
#define FABLE_RETAIL_VT_NGAMETEXT_CDATABANK
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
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
CBankFileAsync::CBankFileAsync() { Instead("CBankFileAsync::CBankFileAsync", this); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CResource::CResource() { }
CResourceBank::CResourceBank() { Instead("CResourceBank::CResourceBank", this); }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBankFileAsync::~CBankFileAsync() { Whole("CBankFileAsync::~CBankFileAsync", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
NGameText::CDataBank::~CDataBank() { Whole("NGameText::CDataBank::~CDataBank", this); }
CFailedAllocationHandler::~CFailedAllocationHandler() { Log("CFailedAllocationHandler::~CFailedAllocationHandler", this); }
CResource::~CResource() { }
CResourceBank::~CResourceBank() { Whole("CResourceBank::~CResourceBank", this); }
CResourceList::~CResourceList() { }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Log("CBankFileAsync::Close", this); }
void NGameText::CDataBank::Close() { Log("NGameText::CDataBank::Close", this); }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
unsigned long NGameText::CDataBank::GetDataFormatVersion() { Log("NGameText::CDataBank::GetDataFormatVersion", this); return 0; }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CCharString NGameText::CDataBank::GetEnumerationType(unsigned long) const { Log("NGameText::CDataBank::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
CDateAndTime NGameText::CDataBank::GetLastModifiedTime(CCharString const &) { Log("NGameText::CDataBank::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CResourceList::HandleFailedAllocation(unsigned long) { Log("CResourceList::HandleFailedAllocation", this); return false; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void NGameText::CDataBank::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("NGameText::CDataBank::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void NGameText::CDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("NGameText::CDataBank::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
void CResource::OnResourceLoadAborted() { Log("CResource::OnResourceLoadAborted", this); }
void CResource::OnResourceLoaded() { Log("CResource::OnResourceLoaded", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFileAsync::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
void CBankFileAsync::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenFileReadWrite", this); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
bool CBankFileAsync::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFileAsync::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFileAsync::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenReadWrite", this); }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
void CResourceList::SetMaximumMemory(unsigned long size) { CHECK(size == 0x10000); Log("CResourceList::SetMaximumMemory", this); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static const Slot g_table0[] = {                       // class table 0x0129B4D4 of Fable.exe
    { 1, 2, "CBankFileAsync::OpenReadOnly" },
    { 2, 3, "CBankFileAsync::OpenReadWrite" },
    { 3, 2, "CBankFileAsync::OpenFileReadOnly" },
    { 4, 3, "CBankFileAsync::OpenFileReadWrite" },
    { 5, 0, "NGameText::CDataBank::Close" },
    { 6, 5, "CBankFile::AddEntryMultipleFiles" },
    { 7, 0, "CBankFile::Update" },
    { 8, 0, "NGameText::CDataBank::GetDataFormatVersion" },
    { 9, 0, "CBankFile::AdjustUpdateEntries" },
    { 10, 2, "NGameText::CDataBank::NotifyBankSize" },
    { 11, 0, "CBankFile::NotifyBankOpened" },
    { 12, 3, "NGameText::CDataBank::NotifyEntryAdded" },
    { 13, 3, "CBankFile::NotifyEntryUpdated" },
    { 14, 1, "CBankFile::NotifyEntryRemoved" },
    { 15, 0, "CBankFile::NotifyPostEntriesLoaded" },
    { 16, 7, "CBankFile::PrepareDataForInclusion" },
    { 17, 2, "CBankFile::IsDiskFile" },
    { 18, 2, "NGameText::CDataBank::GetLastModifiedTime" },
    { 19, 2, "NGameText::CDataBank::GetEnumerationType" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB);
    NGameText::CDataBank* object = (NGameText::CDataBank*)memory; object->CDataBank::CDataBank();
    EXPECT("CBankFileAsync::CBankFileAsync0 CResourceBank::CResourceBank164 CResourceList::SetMaximumMemory168 ");
    CHECK(At<unsigned long>(memory, 0x1e0) == 0);
    CHECK(At<unsigned long>(memory, 0x1e4) == 0);
    CHECK(At<unsigned long>(memory, 0x1e8) == 0);
    CHECK(At<unsigned long>(memory, 0x1ec) == 0);
    CHECK(At<unsigned long>(memory, 0x1f8) == 0);
    CHECK(At<unsigned long>(memory, 0x204) == 0);
    CHECK(At<unsigned long>(memory, 0x208) == 0);
    CHECK(At<unsigned long>(memory, 0x20c) == 0);
    CHECK(At<unsigned long>(memory, 0x210) == 0);
    CHECK(At<unsigned long>(memory, 0x19c) == 0);
    CheckTable(memory + 0x0, g_table0);
    // Slot 0 of the class table at +0x164 (CResourceBank part): the same deletion, called with the address of that part.
    { union { void* at; void* (Any::*call)(unsigned int); } thunk; void** first = *(void***)memory; void** second = *(void***)(memory + 0x164); CHECK(first[0] != second[0]); thunk.at = second[0];
      memory = Memory(0); *(void***)memory = first; *(void***)(memory + 0x164) = second;
      CHECK((((Any*)(memory + 0x164))->*thunk.call)(0) == memory); EXPECT("NGameText::CDataBank::~CDataBank0 "); memory = Memory(0); *(void***)memory = first; }
    // Slot 0, the deleting destructor: on a cleared object with the same class table, first without and then with the free of the memory.
    void** table = *(void***)memory; union { void* at; void* (Any::*call)(unsigned int); } slot; slot.at = table[0];
    for (unsigned int flag = 0; flag < 2; ++flag) {
        memory = Memory(0); *(void***)memory = table;
        CHECK((((Any*)memory)->*slot.call)(flag) == memory);
        if (flag) EXPECT("NGameText::CDataBank::~CDataBank0 delete "); else EXPECT("NGameText::CDataBank::~CDataBank0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "009cb730_TEST FAIL\n" : "009cb730_TEST PASS\n");
    return g_fails ? 1 : 0;
}
