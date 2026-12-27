// Behaviour test for 0x009D6490: CBankFileAsync::~CBankFileAsync() -- under the lock of the bank stops every read that still runs, leaves the failure handler, then the members and the bank file go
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
// Stand-ins.
CCharString::CCharString(const CCharString&) : PStringData(0) { }
CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool try_only) : CriticalSection(section) { CHECK((char*)&section == g_obj + 0x14c && !try_only); Log("CCriticalSectionLock::CCriticalSectionLock", this); }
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

static void Test()
{
    char* memory = Bank(); ((CBankFileAsync*)memory)->CBankFileAsync::~CBankFileAsync();
    EXPECT("CCriticalSectionLock::CCriticalSectionLock- CCriticalSectionLock::Release- CCriticalSectionLock::~CCriticalSectionLock- List144 CBankFile::~CBankFile0 ");
    CHECK(At<long>(memory, 0x14c) == 0);                                         // DeleteCriticalSection ran
    // One read is alive: the first Abort refuses, the lock is given up for a moment, the second one succeeds. The bank also has a failure handler and three counted pointers.
    memory = Bank(); void** head = At<void**>(memory, 0x128); void** node = (void**)malloc(20); node[0] = 0; node[1] = head; node[2] = node[3] = 0; node[4] = g_blob; head[1] = head[2] = head[3] = node;
    At<long>(memory, 0x12c) = 1; At<void*>(memory, 0x114) = Info(1); At<void*>(memory, 0x11c) = Info(1); At<void*>(memory, 0x120) = g_blob + 0x100; At<void*>(memory, 0x124) = Info(1);
    ((CBankFileAsync*)memory)->CBankFileAsync::~CBankFileAsync();
    EXPECT("CCriticalSectionLock::CCriticalSectionLock- Abort CCriticalSectionLock::Release- CCriticalSectionLock::Lock- Abort Rebalance CCriticalSectionLock::Release- Unregister CCriticalSectionLock::~CCriticalSectionLock- List144 Release delete Release delete Release delete CBankFile::~CBankFile0 ");
}

int main()
{
    Test();
    printf(g_fails ? "009d6490_TEST FAIL\n" : "009d6490_TEST PASS\n");
    return g_fails ? 1 : 0;
}
