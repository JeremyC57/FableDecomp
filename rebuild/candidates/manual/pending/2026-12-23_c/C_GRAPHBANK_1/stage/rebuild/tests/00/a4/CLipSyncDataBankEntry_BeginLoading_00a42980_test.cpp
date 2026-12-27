// Behaviour test for 0x00A42980: CLipSyncDataBankEntry::BeginLoading(unsigned long index, CLipSyncDataBank& bank) -- makes the data of the entry when there is none, starts the read of the whole bank entry and puts the data in the loading queue
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileAsync.h"
#include "engine/CResource.h"
#include "engine/CResourceBank.h"
#include "engine/EThreadedFilePriority.h"
#include "engine/CBankFileAsyncEntry.h"
class CLipSyncDataBank;
class CLipSyncDataBankEntry {                                                      // as engine/CLipSyncDataBankEntry.h, with every function declared only
public:
    class CData;
private:
    friend struct Access;
    void BeginLoading(unsigned long index, CLipSyncDataBank& bank);
public:
    void* Data; float Duration;
};
class CLipSyncDataBankEntry::CData : public CResource {
public:
    CData(CLipSyncDataBankEntry& owner, CLipSyncDataBank& bank); virtual ~CData();
    virtual bool UnloadResource(); virtual bool IsResourceLoaded() const; virtual void OnResourceLoaded(); void BuildLipSync();
    void* Members[6];
};
#include "engine/CDateAndTime.h"
extern EThreadedFilePriority LipSyncLoadingPriority;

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
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
static char* g_queued; static int g_released;
static void __fastcall ReleaseEntry(void* data) { CHECK(data == g_blob + 0x380); ++g_released; }
static void* Block(void* data, void (__fastcall* release)(void*)) { void** p = (void**)malloc(12); p[0] = (void*)1; p[1] = (void*)release; p[2] = data; return p; }
// Stand-ins.
// The read priority stands with the constructors above.
CResource::CResource() { Log("CResource::CResource", this); IVRefCount = 1; }
CResource::~CResource() { Log("CResource::~CResource", this); }
void CResourceBank::AddToLoadingQueue(CResource& resource) { CHECK((void*)this == g_blob + 0x200); g_queued = (char*)&resource; strcat(g_log, "Queue "); }
CCountedPointer<CBankFileAsyncData> CBankFileAsyncEntry::BeginReadDataAutoAlloc(unsigned long offset, unsigned long size, EThreadedFilePriority priority) { CHECK((void*)this == g_blob + 0x380 && offset == 0 && size == 1234 && priority == LipSyncLoadingPriority); strcat(g_log, "Read "); CCountedPointer<CBankFileAsyncData> data; ((void**)&data)[0] = g_blob + 0x300; ((void**)&data)[1] = Block(g_blob + 0x300, Release); return data; }
void CLipSyncDataBankEntry::CData::BuildLipSync() { Log("Build", this); }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
CCountedPointer<CBankFileAsyncEntry> CBankFileAsync::GetAsyncEntry(unsigned long index) { CHECK((void*)this == g_blob && index == 77); strcat(g_log, "Entry "); CCountedPointer<CBankFileAsyncEntry> entry; ((void**)&entry)[0] = g_blob + 0x380; ((void**)&entry)[1] = Block(g_blob + 0x380, ReleaseEntry); return entry; }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { CHECK((void*)this == g_blob && index == 77); strcat(g_log, "Size "); return 1234; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CLipSyncDataBankEntry::CData::IsResourceLoaded() const { Log("CLipSyncDataBankEntry::CData::IsResourceLoaded", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
EThreadedFilePriority LipSyncLoadingPriority = (EThreadedFilePriority)2;
void CResource::OnResourceLoadAborted() { Log("CResource::OnResourceLoadAborted", this); }
void CResource::OnResourceLoaded() { Log("CResource::OnResourceLoaded", this); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }

static const Slot g_slots[] = {                       // class table 0x0129D3A4 of Fable.exe
    { 1, 0, "CIVCountedPointeeBase::Delete" },
    { 3, 0, "CResource::GetUnloadableMemory" },
    { 4, 0, "CLipSyncDataBankEntry::CData::IsResourceLoaded" },
    { 6, 1, "CResource::CanAbortResourceLoad" },
    { 7, 0, "CResource::OnResourceLoadAborted" },
    { 8, 0, "CResource::GetDebugMemoryInUse" },
    { 9, 0, "CResource::ResetDebugMemoryInUse" },
    { 0, 0, 0 } };
struct Access { static void Begin(void* entry, unsigned long index, void* bank) { ((CLipSyncDataBankEntry*)entry)->BeginLoading(index, *(CLipSyncDataBank*)bank); } };
static void CheckData(char* data, void* owner, void* bank) { CHECK(At<int>(data, 0x1C) == 0 && At<int>(data, 0x20) == 0 && At<void*>(data, 0x2C) == owner && At<void*>(data, 0x30) == bank); }
static void Test()
{
    CHECK(sizeof(CLipSyncDataBankEntry::CData) == 0x34); void* entry[2] = { 0, 0 }; char* memory = Memory(0xAB);          // 0x00A43580
    new (memory) CLipSyncDataBankEntry::CData(*(CLipSyncDataBankEntry*)entry, *(CLipSyncDataBank*)g_blob); EXPECT("CResource::CResource0 "); CheckData(memory, entry, g_blob); CHECK(At<int>(memory, 0x24) == 0 && At<int>(memory, 0x28) == 0);
    void** table = *(void***)memory; CheckTable(memory, g_slots);
    *(void**)(g_blob + 0x170) = g_blob + 0x200; Access::Begin(entry, 77, g_blob); char* data = (char*)entry[0]; CHECK(data != 0 && data == g_queued);      // 0x00A42980
    EXPECT("CResource::CResource- Entry Size Read Queue delete "); CHECK(g_released == 1 && *(void***)data == table && At<long>(data, 4) == 1); CheckData(data, entry, g_blob);
    CHECK(At<void*>(data, 0x24) == g_blob + 0x300 && *At<long*>(data, 0x28) == 1); Access::Begin(entry, 78, g_blob); EXPECT(""); CHECK(entry[0] == data);   // a second call finds the data and does nothing
    for (int run = 0; run < 4; ++run) {                                           // 0x00A42A80: no samples; samples that somebody else holds too; samples of this data alone, twice
        memory = Memory(0); *(void***)memory = table; long info = run == 1 ? 2 : 1; if (run) { At<void*>(memory, 0x1C) = g_blob; At<void*>(memory, 0x20) = &info; } Item held(run == 3 ? 2 : 1); void* owner[2] = { &held, 0 }; At<void*>(memory, 0x2C) = owner;
        bool gone = ((CLipSyncDataBankEntry::CData*)memory)->CLipSyncDataBankEntry::CData::UnloadResource(); CHECK(gone == (run >= 2) && owner[0] == (run >= 2 ? 0 : &held) && held.Count == (run < 2 || run == 3 ? 1 : 0)); if (run == 2) EXPECT("Delete "); else EXPECT("");
    }
    memory = Memory(0); ((CLipSyncDataBankEntry::CData*)memory)->CLipSyncDataBankEntry::CData::OnResourceLoaded(); EXPECT("Build0 ");                      // 0x00A42FB0
    for (int run = 0; run < 4; ++run) {                                           // 0x00A437B0: the file data, then the samples
        memory = Memory(0); *(void***)memory = table; At<void*>(memory, 0x1C) = At<void*>(memory, 0x24) = g_blob; At<void*>(memory, 0x20) = Info(run < 2 ? 1 : 2); long* kept = At<long*>(memory, 0x20); At<void*>(memory, 0x28) = Info(1);
        CHECK((((Any*)memory)->*SlotOf(table, 0))(run & 1) == memory); if (run >= 2) CHECK(kept[0] == 1); Want(run < 2 ? "Release delete Release delete CResource::~CResource0 " : "Release delete CResource::~CResource0 ", -1); if (run & 1) Want("delete ", -1); CheckWant(__LINE__);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a42980_TEST FAIL\n" : "00a42980_TEST PASS\n");
    return g_fails ? 1 : 0;
}
