// Behaviour test for 0x00A27350: CMeshDataBank::~CMeshDataBank() -- closes the meshes and uninitialises the animation manager, then the members are destroyed from the last to the first
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_C3DMESHINFO_RESET
#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_VT_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_CLOSE
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CMESHDATABANK_MEMBERS
#define FABLE_RETAIL_C3DANIMATIONMANAGER_HP7_DECLS
#include "engine/C3DMeshFileXLoader.h"
#include "engine/C3DAnimFileXLoader.h"
#include "engine/C3DAnimationManager.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CPhysicsMeshInfo.h"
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
static char g_big[0x460]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
static bool g_inList;                                                             // inside ~CResourceList: its member and its base make no notes
static void** g_table;
class Part { public: Part(const char* name) : Name(name) { } virtual ~Part() { strcat(g_log, Name); } const char* Name; };            // an object that says its name when it ends
static void __fastcall ReleaseTag(void* data) { sprintf(g_log + strlen(g_log), "Release%x ", (unsigned char*)data - g_blob); }
static void* Block(void* data, long owners) { void** p = (void**)malloc(12); p[0] = (void*)owners; p[1] = (void*)ReleaseTag; p[2] = data; return p; }
// Stand-ins.
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBankFileAsync::~CBankFileAsync() { Whole("CBankFileAsync::~CBankFileAsync", this); }
CBankStateBlock::~CBankStateBlock() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CFailedAllocationHandler::~CFailedAllocationHandler() { g_inList = false; }
CMeshBankStateBlock::~CMeshBankStateBlock() { CHECK((char*)this == g_obj + 0x42C); strcat(g_log, "State "); }
CResource::~CResource() { if (!g_inList) Log("CResource::~CResource", this); }
CResourceBank::~CResourceBank() { Whole("CResourceBank::~CResourceBank", this); }
CResourceList::~CResourceList() { Log("CResourceList::~CResourceList", this); g_inList = true; }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Log("CBankFileAsync::Close", this); }
void CMeshDataBank::Close() { Log("CMeshDataBank::Close", this); }
void CMeshDataBank::CloseMeshes() { CHECK((char*)this == g_obj); g_table = *(void***)this; strcat(g_log, "CloseMeshes "); }
unsigned long CMeshBankStateBlock::CreateCRC() { Log("CMeshBankStateBlock::CreateCRC", this); return 0; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
unsigned long CMeshDataBank::GetDataFormatVersion() { Log("CMeshDataBank::GetDataFormatVersion", this); return 0; }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
void CMeshBankStateBlock::GetDefault(CBankStateBlock &) { Log("CMeshBankStateBlock::GetDefault", this); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CCharString CMeshDataBank::GetEnumerationType(unsigned long) const { Log("CMeshDataBank::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CResourceList::HandleFailedAllocation(unsigned long) { Log("CResourceList::HandleFailedAllocation", this); return false; }
void CMeshDataBank::InitialiseEntry(unsigned long, unsigned long, CArray<char> const &) { Log("CMeshDataBank::InitialiseEntry", this); }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CMeshDataBank::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CMeshDataBank::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CMeshDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CMeshDataBank::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CMeshDataBank::NotifyEntryRemoved(unsigned long) { Log("CMeshDataBank::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CMeshDataBank::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CMeshDataBank::NotifyEntryUpdated", this); }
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
void CMeshDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CMeshDataBank::PrepareDataForInclusion", this); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
void CMeshBankStateBlock::Set(CBankStateBlock const *) { Log("CMeshBankStateBlock::Set", this); }
unsigned long CMeshDataBank::Sizeof() const { Log("CMeshDataBank::Sizeof", this); return 0; }
void C3DAnimationManager::Uninitialise() { sprintf(g_log + strlen(g_log), "Uninitialise%02x ", this ? (unsigned char*)this - g_blob : 0); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static const Slot g_slots[] = {                       // class table 0x0129CE94 of Fable.exe
    { 1, 2, "CBankFileAsync::OpenReadOnly" },
    { 2, 3, "CBankFileAsync::OpenReadWrite" },
    { 3, 2, "CBankFileAsync::OpenFileReadOnly" },
    { 4, 3, "CBankFileAsync::OpenFileReadWrite" },
    { 5, 0, "CMeshDataBank::Close" },
    { 6, 5, "CBankFile::AddEntryMultipleFiles" },
    { 7, 0, "CBankFile::Update" },
    { 8, 0, "CMeshDataBank::GetDataFormatVersion" },
    { 9, 0, "CBankFile::AdjustUpdateEntries" },
    { 10, 2, "CMeshDataBank::NotifyBankSize" },
    { 11, 0, "CBankFile::NotifyBankOpened" },
    { 12, 3, "CMeshDataBank::NotifyEntryAdded" },
    { 13, 3, "CMeshDataBank::NotifyEntryUpdated" },
    { 14, 1, "CMeshDataBank::NotifyEntryRemoved" },
    { 15, 0, "CBankFile::NotifyPostEntriesLoaded" },
    { 16, 7, "CMeshDataBank::PrepareDataForInclusion" },
    { 17, 2, "CBankFile::IsDiskFile" },
    { 18, 2, "CBankFile::GetLastModifiedTime" },
    { 19, 2, "CMeshDataBank::GetEnumerationType" },
    { 20, 0, "CMeshDataBank::Sizeof" },
    { 21, 3, "CMeshDataBank::InitialiseEntry" },
    { 0, 0, 0 } };
static void Set(char* bank, int offset, int tag, long owners) { At<void*>(bank, offset) = g_blob + tag; At<void*>(bank, offset + 4) = Block(g_blob + tag, owners); }
static void List(char* bank, int offset, int stride, int count, const char* name) { char* at = (char*)calloc(count ? count : 1, stride); At<char*>(bank, offset) = at; At<char*>(bank, offset + 4) = At<char*>(bank, offset + 8) = at + stride * count; for (int i = 0; i < count && name; ++i) new (at + stride * i) Part(name); }
static void Fill(char* bank)
{
    At<void*>(bank, 0x164) = new Part("MeshLoader "); At<void*>(bank, 0x168) = new Part("AnimLoader "); for (int i = 0; i < 4; ++i) Set(bank, 0x360 + 8 * i, 0x10 + i, i == 1 ? 2 : 1);
    List(bank, 0x380, 4, 3, 0); List(bank, 0x38C, 0x60, 2, "Mesh "); List(bank, 0x398, 0x10, 2, "Physics "); List(bank, 0x3A4, 0x28, 2, "Animation "); List(bank, 0x3B0, 8, 2, 0); Set(At<char*>(bank, 0x3B0), 0, 0x20, 1); Set(At<char*>(bank, 0x3B0), 8, 0x21, 1);
    Set(bank, 0x3C0, 0x30, 1); char* head = (char*)calloc(1, 0x20); char* node = (char*)calloc(1, 0x20); At<char*>(head, 4) = node; At<char*>(head, 8) = At<char*>(head, 0xC) = node; At<char*>(node, 4) = head; At<char*>(bank, 0x3C8) = head; At<long>(bank, 0x3CC) = 1;
    List(bank, 0x3DC, 4, 3, 0); Set(bank, 0x3F0, 0x31, 1); Set(bank, 0x3F8, 0x32, 1); Set(bank, 0x41C, 0x33, 1);
}
static void Test()
{
    CHECK(sizeof(CMeshDataBank) == 0x460);
    for (int run = 0; run < 4; ++run) {                                           // 0x00A27350 with every member filled, then with nothing in it; 0x00A2E370 with both flags
        char* memory = Big(0); if (run) *(void***)memory = g_table; if (run != 1) Fill(memory); else { At<char*>(memory, 0x3C8) = 0; }
        if (run < 2) ((CMeshDataBank*)memory)->CMeshDataBank::~CMeshDataBank(); else CHECK((((Any*)memory)->*SlotOf(g_table, 0))(run - 2) == memory);
        Want("CloseMeshes ", -1); Want(run == 1 ? "Uninitialise00 " : "Uninitialise30 ", -1); Want("State ", -1);
        if (run == 1) Want("CCharString::~CCharString", 0x3BC);
        else { Want("Release33 delete Release32 delete Release31 delete ", -1); Want("CCharString::~CCharString- Release30 delete CCharString::~CCharString3bc Release20 delete Release21 delete Animation Animation Physics Physics Mesh Mesh Release13 delete Release12 delete Release10 delete ", -1); }
        for (int i = 3; i >= 0; --i) { static const int banks[4] = { 0x170, 0x1EC, 0x268, 0x2E4 }; Want("CResourceBank::~CResourceBank", banks[i]); } Want("CCharString::~CCharString", 0x16C); if (run != 1) Want("AnimLoader delete MeshLoader delete ", -1); Want("CBankFileAsync::~CBankFileAsync", 0); if (run == 3) Want("delete ", -1); CheckWant(__LINE__);
    }
    char* memory = Big(0); *(void***)memory = g_table; CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00a27350_TEST FAIL\n" : "00a27350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
