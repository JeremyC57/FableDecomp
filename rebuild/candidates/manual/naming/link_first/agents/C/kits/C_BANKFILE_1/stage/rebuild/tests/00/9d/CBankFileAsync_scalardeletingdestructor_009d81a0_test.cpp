// Behaviour test for 0x009D81A0: CBankFileAsync::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CBankFileAsync's vftable 0x0129B8D4
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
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
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANK_DISCARD_PASS33
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CBANKFILEASYNCDATA_ABORT
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_UI_SET_ERASE_POSITION_PASS30
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CDateAndTime.h"
#pragma comment(lib, "kernel32.lib")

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
static void* ListHead() { void** n = (void**)malloc(16); n[0] = n[1] = n; return n; }   // the head node of an empty list
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* section);
class CLoadingMemoryFailureHandler { public: void UnregisterBank(CBankFileAsync* bank); };
static int g_aborts;
static void* TreeHead() { void** n = (void**)malloc(20); n[0] = n[1] = 0; n[2] = n[3] = n; return n; }
static char* Bank()                                                              // an object with empty containers and a real critical section
{
    char* memory = Memory(0); At<void*>(memory, 0x128) = TreeHead(); At<void*>(memory, 0x134) = TreeHead(); At<void*>(memory, 0x144) = ListHead();
    InitializeCriticalSection((_RTL_CRITICAL_SECTION*)(memory + 0x14c)); g_aborts = 0; return memory;
}
static void** g_seen;
// Stand-ins.
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool try_only) : CriticalSection(section) { CHECK((char*)&section == g_obj + 0x14c && !try_only); g_seen = *(void***)g_obj; Log("CCriticalSectionLock::CCriticalSectionLock", this); }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCriticalSectionLock::~CCriticalSectionLock() { Log("CCriticalSectionLock::~CCriticalSectionLock", this); }
bool CBankFileAsyncData::Abort() { CHECK((void*)this == (void*)g_blob); sprintf(g_log + strlen(g_log), "Abort "); return ++g_aborts == 2; }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Log("CBankFileAsync::Close", this); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
void CCriticalSectionLock::Lock() { Log("CCriticalSectionLock::Lock", this); }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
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
void CCriticalSectionLock::Release() { Log("CCriticalSectionLock::Release", this); }
void CLoadingMemoryFailureHandler::UnregisterBank(CBankFileAsync* bank) { CHECK((void*)this == (void*)(g_blob + 0x100) && (char*)bank == g_obj); strcat(g_log, "Unregister "); }
void CBankFile::Update() { Log("CBankFile::Update", this); }
template<> void std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *> >::_M_erase(std::_Rb_tree_node<CBankFileAsyncData *> *) { Log("std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *> >::_M_erase", this); }
std::_Rb_tree_node_base* std::_Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*&, _Rb_tree_node_base*&, _Rb_tree_node_base*&) { strcat(g_log, "Rebalance "); return node; }
template<> void std::_List_base<CCountedPointer<CBankFileAsyncData>, std::allocator<CCountedPointer<CBankFileAsyncData> > >::clear() { Log("List", this); }

static const Slot g_table[] = {                       // class table 0x0129B8D4 of Fable.exe
    { 1, 2, "CBankFileAsync::OpenReadOnly" },
    { 2, 3, "CBankFileAsync::OpenReadWrite" },
    { 3, 2, "CBankFileAsync::OpenFileReadOnly" },
    { 4, 3, "CBankFileAsync::OpenFileReadWrite" },
    { 5, 0, "CBankFileAsync::Close" },
    { 6, 5, "CBankFile::AddEntryMultipleFiles" },
    { 7, 0, "CBankFile::Update" },
    { 9, 0, "CBankFile::AdjustUpdateEntries" },
    { 10, 2, "CBankFile::NotifyBankSize" },
    { 11, 0, "CBankFile::NotifyBankOpened" },
    { 12, 3, "CBankFile::NotifyEntryAdded" },
    { 13, 3, "CBankFile::NotifyEntryUpdated" },
    { 14, 1, "CBankFile::NotifyEntryRemoved" },
    { 15, 0, "CBankFile::NotifyPostEntriesLoaded" },
    { 16, 7, "CBankFile::PrepareDataForInclusion" },
    { 17, 2, "CBankFile::IsDiskFile" },
    { 18, 2, "CBankFile::GetLastModifiedTime" },
    { 19, 2, "CBankFile::GetEnumerationType" },
    { 0, 0, 0 } };
class CThreadedBank : public CBankFileAsync { public: virtual unsigned long GetDataFormatVersion() { return 0; } };
static void Test()
{
    char* memory = Bank(); ((CBankFileAsync*)memory)->CBankFileAsync::~CBankFileAsync(); g_log[0] = 0;
    void** table = g_seen; union { void* at; void* (Any::*call)(unsigned int); } slot; slot.at = table[0];
    for (unsigned int flag = 0; flag < 2; ++flag) {
        memory = Bank(); *(void***)memory = table;
        CHECK((((Any*)memory)->*slot.call)(flag) == memory);
        if (flag) EXPECT("CCriticalSectionLock::CCriticalSectionLock- CCriticalSectionLock::Release- CCriticalSectionLock::~CCriticalSectionLock- List144 CBankFile::~CBankFile0 delete "); else EXPECT("CCriticalSectionLock::CCriticalSectionLock- CCriticalSectionLock::Release- CCriticalSectionLock::~CCriticalSectionLock- List144 CBankFile::~CBankFile0 ");
    }
    memory = Bank(); *(void***)memory = table; CheckTable(memory, g_table);
}

int main()
{
    Test();
    printf(g_fails ? "009d81a0_TEST FAIL\n" : "PASS_009d81a0\n");
    return g_fails ? 1 : 0;
}
