// Behaviour test for 0x009FEA20: CGraphicDataBank::CGraphicDataBank() -- empty lists, the default state block, no pixel formats and no blank textures; makes the texture manager of the bank
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define private private: friend struct Access; private
#define protected protected: friend struct Access; protected
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CGRAPHICINFO_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CTextureManager.h"
#include "engine/CDateAndTime.h"
#undef private
#undef protected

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
static char g_big[0x30C]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
static bool g_inList;                                                             // inside ~CResourceList: its member and its base make no notes
// A constructor with base classes and members: their notes are taken out again, from the last note of the text on.
static void Built(const char* first, const char* what, const void* where) { char s[128]; sprintf(s, "%s%x ", first, (unsigned)((const char*)where - g_obj)); char* at = 0; for (char* p = g_log; (p = strstr(p, s)) != 0; ++p) at = p; if (at) *at = 0; Log(what, where); }
static const void* g_manager; 
class Frame { public: virtual ~Frame() { strcat(g_log, "Frame "); } long Rest[3]; };                  // a frame as the list destroys it: by slot 0 of its table
// Stand-ins.
CBankFile::CBankFile() { Instead("CBankFile::CBankFile", this); }
CBankFileAsync::CBankFileAsync() { g_log[0] = 0; Log("CBankFileAsync::CBankFileAsync", this); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CResource::CResource() { Log("CResource::CResource", this); IVRefCount = 1; }
CResourceBank::CResourceBank() { Built("CBaseClassNonCopyable::CBaseClassNonCopyable", "CResourceBank::CResourceBank", this); }
CResourceList::CResourceList()
{
    char s[64]; unsigned offset = (unsigned)((char*)this + 4 - g_obj); if (offset < 0x400) sprintf(s, "CResource::CResource%x ", offset); else strcpy(s, "CResource::CResource- ");
    size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0;      // the note of its member at +4 is taken out again
    Log("CResourceList::CResourceList", this);
}
CTextureManager::CTextureManager() { g_log[strlen(g_log) - strlen("CBaseClassNonCopyable::CBaseClassNonCopyable- ")] = 0; g_manager = this; strcat(g_log, "Manager "); }
CBankFile::~CBankFile() { Whole("CBankFile::~CBankFile", this); }
CBankFileAsync::~CBankFileAsync() { Whole("CBankFileAsync::~CBankFileAsync", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CFailedAllocationHandler::~CFailedAllocationHandler() { g_inList = false; }
CResource::~CResource() { if (!g_inList) Log("CResource::~CResource", this); }
CResourceBank::~CResourceBank() { Whole("CResourceBank::~CResourceBank", this); }
CResourceList::~CResourceList() { Log("CResourceList::~CResourceList", this); g_inList = true; }
CTextureManager::~CTextureManager() { Log("CTextureManager::~CTextureManager", this); }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Log("CBankFileAsync::Close", this); }
unsigned long CGraphicBankStateBlock::CreateCRC() { Log("CGraphicBankStateBlock::CreateCRC", this); return 0; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
unsigned long CGraphicDataBank::GetDataFormatVersion() { Log("CGraphicDataBank::GetDataFormatVersion", this); return 0; }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
void CGraphicBankStateBlock::GetDefault(CBankStateBlock &) { Log("CGraphicBankStateBlock::GetDefault", this); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
unsigned long CGraphicDataBank::GetGraphicFrameHeight(unsigned long, unsigned long) const { Log("CGraphicDataBank::GetGraphicFrameHeight", this); return 0; }
unsigned long CGraphicDataBank::GetGraphicFrameWidth(unsigned long, unsigned long) const { Log("CGraphicDataBank::GetGraphicFrameWidth", this); return 0; }
unsigned long CGraphicDataBank::GetGraphicMaxHeight(unsigned long) const { Log("CGraphicDataBank::GetGraphicMaxHeight", this); return 0; }
unsigned long CGraphicDataBank::GetGraphicMaxWidth(unsigned long) const { Log("CGraphicDataBank::GetGraphicMaxWidth", this); return 0; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
unsigned long CGraphicDataBank::GetNoFramesInGraphic(unsigned long) const { Log("CGraphicDataBank::GetNoFramesInGraphic", this); return 0; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CResourceList::HandleFailedAllocation(unsigned long) { Log("CResourceList::HandleFailedAllocation", this); return false; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
bool CGraphicDataBank::IsUsingSurfaces() const { Log("CGraphicDataBank::IsUsingSurfaces", this); return false; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CGraphicDataBank::NotifyBankOpened() { Log("CGraphicDataBank::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CGraphicDataBank::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CGraphicDataBank::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CGraphicDataBank::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CGraphicDataBank::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CGraphicDataBank::NotifyEntryRemoved(unsigned long) { Log("CGraphicDataBank::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CGraphicDataBank::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CGraphicDataBank::NotifyEntryUpdated", this); }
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
void CGraphicDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CGraphicDataBank::PrepareDataForInclusion", this); }
template<> void CCountedPointer<CTextureManager>::Reset(CTextureManager* manager) { CHECK(manager == g_manager && At<int>(this, 0) == 0 && At<int>(this, 4) == 0); At<void*>(this, 0) = manager; Log("Reset", this); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
void CGraphicBankStateBlock::Set(CBankStateBlock const *) { Log("CGraphicBankStateBlock::Set", this); }
void CTexture::Uninitialise() { Log("CTexture::Uninitialise", this); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }
void CBankFile::Update() { Log("CBankFile::Update", this); }

static const Slot g_bank[] = {                       // class table 0x0129C8CC of Fable.exe
    { 1, 2, "CBankFileAsync::OpenReadOnly" },
    { 2, 3, "CBankFileAsync::OpenReadWrite" },
    { 3, 2, "CBankFileAsync::OpenFileReadOnly" },
    { 4, 3, "CBankFileAsync::OpenFileReadWrite" },
    { 6, 5, "CBankFile::AddEntryMultipleFiles" },
    { 7, 0, "CBankFile::Update" },
    { 8, 0, "CGraphicDataBank::GetDataFormatVersion" },
    { 9, 0, "CBankFile::AdjustUpdateEntries" },
    { 10, 2, "CGraphicDataBank::NotifyBankSize" },
    { 11, 0, "CGraphicDataBank::NotifyBankOpened" },
    { 12, 3, "CGraphicDataBank::NotifyEntryAdded" },
    { 13, 3, "CGraphicDataBank::NotifyEntryUpdated" },
    { 14, 1, "CGraphicDataBank::NotifyEntryRemoved" },
    { 15, 0, "CBankFile::NotifyPostEntriesLoaded" },
    { 16, 7, "CGraphicDataBank::PrepareDataForInclusion" },
    { 17, 2, "CBankFile::IsDiskFile" },
    { 18, 2, "CBankFile::GetLastModifiedTime" },
    { 19, 2, "CBankFile::GetEnumerationType" },
    { 20, 1, "CGraphicDataBank::GetNoFramesInGraphic" },
    { 21, 2, "CGraphicDataBank::GetGraphicFrameWidth" },
    { 22, 2, "CGraphicDataBank::GetGraphicFrameHeight" },
    { 23, 1, "CGraphicDataBank::GetGraphicMaxWidth" },
    { 24, 1, "CGraphicDataBank::GetGraphicMaxHeight" },
    { 25, 0, "CGraphicDataBank::IsUsingSurfaces" },
    { 0, 0, 0 } };
static const Slot g_state[] = {                       // class table 0x0129C888 of Fable.exe
    { 1, 1, "CGraphicBankStateBlock::GetDefault" },
    { 2, 0, "CGraphicBankStateBlock::CreateCRC" },
    { 3, 1, "CGraphicBankStateBlock::Set" },
    { 0, 0, 0 } };
struct Access { static void CloseGraphics(char* bank) { ((CGraphicDataBank*)bank)->CloseGraphics(); } };
static void Fill(char* bank)                                                     // two graphics with frames, two frames
{
    char* graphics = (char*)calloc(2, 0x2C); char* frames = (char*)calloc(2, 0x10); for (int i = 0; i < 2; ++i) { At<void*>(graphics + 0x2C * i, 0x20) = bank; At<void*>(graphics + 0x2C * i, 0x28) = frames; new (frames + 0x10 * i) Frame; }
    At<char*>(bank, 0x1E0) = graphics; At<char*>(bank, 0x1E4) = At<char*>(bank, 0x1E8) = graphics + 0x58; At<char*>(bank, 0x1EC) = frames; At<char*>(bank, 0x1F0) = At<char*>(bank, 0x1F4) = frames + 0x20;
}
static void Test()
{
    CHECK(sizeof(CGraphicDataBank) == 0x30C); char* memory = Big(0xAB); const int fill = (int)0xABABABAB; new (memory) CGraphicDataBank;                    // 0x009FEA20
    EXPECT("CBankFileAsync::CBankFileAsync0 CResourceBank::CResourceBank164 Manager Reset280 ");
    for (int k = 0x1E0; k < 0x1F8; k += 4) CHECK(At<int>(memory, k) == 0); CHECK(At<unsigned char>(memory, 0x1F8) == 0 && At<unsigned char>(memory, 0x1F9) == 0xAB);
    for (int k = 0x200; k < 0x238; k += 4) CHECK(At<int>(memory, k) == -1); for (int k = 0x238; k < 0x280; k += 4) CHECK(At<int>(memory, k) == fill); CHECK(At<void*>(memory, 0x280) == g_manager);
    for (int k = 0x288; k < 0x2B4; k += 4) CHECK(At<int>(memory, k) == -1); for (int k = 0x2B4; k < 0x30C; k += 4) CHECK(At<int>(memory, k) == 0);
    void** table = *(void***)memory; void** second = At<void**>(memory, 0x164); CheckTable(memory, g_bank); CheckTable(memory + 0x1FC, g_state);
    for (int run = 0; run < 6; ++run) {                                           // 0x009FEB80; 0x009FECE0 from its slot; 0x009FEBC0; 0x00A01800 with both flags; 0x00A013D0, entered at the CResourceBank part
        memory = Big(0); *(void***)memory = table; At<void**>(memory, 0x164) = second; Fill(memory); At<void*>(memory, 0x280) = g_blob; At<void*>(memory, 0x284) = Info(1); char* graphics = At<char*>(memory, 0x1E0);
        if (run == 0) Access::CloseGraphics(memory); else if (run == 1) { union { void* at; void (Any::*call)(); } u; u.at = table[5]; (((Any*)memory)->*u.call)(); } else if (run == 2) ((CGraphicDataBank*)memory)->CGraphicDataBank::~CGraphicDataBank();
        else if (run < 5) CHECK((((Any*)memory)->*SlotOf(table, 0))(run - 3) == memory); else CHECK((((Any*)(memory + 0x164))->*SlotOf(second, 0))(1) == memory);
        Want("Frame Frame ", -1); Want("CBankFile::Close", 0); if (run == 1) Want("CBankFileAsync::Close", 0);
        if (run < 2) { CHECK(At<int>(graphics, 0x20) == 0 && At<int>(graphics, 0x28) == 0 && At<int>(graphics, 0x4C) == 0 && At<int>(graphics, 0x54) == 0 && At<char*>(memory, 0x1E0) == graphics && At<char*>(memory, 0x1E4) == graphics && At<char*>(memory, 0x1E8) == graphics + 0x58 && At<char*>(memory, 0x1F0) == At<char*>(memory, 0x1EC)); }
        else { for (int i = 10; i >= 0; --i) Want("CTexture::Uninitialise", 0x2B4 + 8 * i); Want("Release delete CResourceBank::~CResourceBank164 CBankFileAsync::~CBankFileAsync0 ", -1); if (run > 3) Want("delete ", -1); CHECK(At<int>(memory, 0x280) == 0 && At<int>(memory, 0x284) == 0); }
        CheckWant(__LINE__);
    }
}

int main()
{
    Test();
    printf(g_fails ? "009fea20_TEST FAIL\n" : "009fea20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
