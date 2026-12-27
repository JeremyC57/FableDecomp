// Behaviour test for 0x00A6A540: CPreallocTexturePool::Initialise(unsigned long pool_index, unsigned long max_size, unsigned long count) -- makes count managed textures and adds each to the list of resources
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_CMANAGEDTEXTUREDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CPREALLOCTEXTUREPOOL_COMPGEN_DTOR
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CTEXTUREMANAGER_POOLS
#define FABLE_RETAIL_CTEXTUREMANAGER_ALLOCATETEXTURE
#define FABLE_RETAIL_TEXTURE_MIP_REDUCE_PASS29
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#include "fable_compiler.h"
#include "engine/CTextureManager.h"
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
static char g_big[0x5D4]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
static bool g_inList;                                                             // inside ~CResourceList: its member and its base make no notes
static void** g_managers; static void** g_pools; static void** g_datas; static const void* g_textures[4]; static const void* g_list[4]; static int g_added;
static void CheckData(char* data, int size, int index)
{
    CHECK(At<int>(data, 0x1C) == 0); for (int k = 0x28; k < 0x40; k += 4) CHECK(At<int>(data, k) == 0); CHECK(At<int>(data, 0x40) == size && At<int>(data, 0x44) == index && At<short>(data, 0x48) == 0 && At<char>(data, 0x4A) == 0);
}
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CResource::CResource() { Log("CResource::CResource", this); IVRefCount = 1; }
CResourceList::CResourceList()
{
    char s[64]; unsigned offset = (unsigned)((char*)this + 4 - g_obj); if (offset < 0x400) sprintf(s, "CResource::CResource%x ", offset); else strcpy(s, "CResource::CResource- ");
    size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0;      // the note of its member at +4 is taken out again
    Log("CResourceList::CResourceList", this);
}
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CFailedAllocationHandler::~CFailedAllocationHandler() { g_inList = false; }
CResource::~CResource() { if (!g_inList) Log("CResource::~CResource", this); }
CResourceList::~CResourceList() { Log("CResourceList::~CResourceList", this); g_inList = true; }
void CResourceList::AddResource(CResource& resource) { g_list[g_added++ & 3] = &resource; Log("CResourceList::AddResource", this); }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CResourceList::HandleFailedAllocation(unsigned long) { Log("CResourceList::HandleFailedAllocation", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
void CResource::OnResourceLoadAborted() { Log("CResource::OnResourceLoadAborted", this); }
void CResource::OnResourceLoaded() { Log("CResource::OnResourceLoaded", this); }
template<> void CCountedPointer<CTexture>::Reset(CTexture* texture) { long* raw = (long*)texture; CHECK(texture && raw[0] == 0 && raw[1] == 0); *(CTexture**)this = texture; g_textures[g_added & 3] = texture; strcat(g_log, "Texture "); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }

static const Slot g_data[] = {                       // class table 0x0129DC24 of Fable.exe
    { 1, 0, "CIVCountedPointeeBase::Delete" },
    { 2, 0, "CResource::UnloadResource" },
    { 3, 0, "CResource::GetUnloadableMemory" },
    { 4, 0, "CResource::IsResourceLoaded" },
    { 5, 0, "CResource::OnResourceLoaded" },
    { 6, 1, "CResource::CanAbortResourceLoad" },
    { 7, 0, "CResource::OnResourceLoadAborted" },
    { 8, 0, "CResource::GetDebugMemoryInUse" },
    { 9, 0, "CResource::ResetDebugMemoryInUse" },
    { 0, 0, 0 } };
static const Slot g_pool[] = {                       // class table 0x0129DC50 of Fable.exe
    { 1, 1, "CResourceList::HandleFailedAllocation" },
    { 0, 0, 0 } };
static const Slot g_manager[] = {                       // class table 0x0129DC5C of Fable.exe
    { 0, 0, 0 } };
static void CheckPool(char* pool, int count, int size, int index, int fill)
{
    CHECK(At<int>(pool, 0x38) == fill && At<int>(pool, 0x3C) == count && At<int>(pool, 0x40) == size && At<int>(pool, 0x44) == index);
}
static void Constructors()
{
    char* memory = Big(0xAB); const int fill = (int)0xABABABAB; new (memory) CTextureManager;                        // 0x00A6A360
    Want("CBaseClassNonCopyable::CBaseClassNonCopyable", 0); for (int i = 0; i < 16; ++i) { if (0x4C + 0x54 * i < 0x400) Want("CResourceList::CResourceList", 0x4C + 0x54 * i); else Want("CResourceList::CResourceList- ", -1); } CheckWant(__LINE__);
    CHECK(At<unsigned char>(memory, 4) == 0 && At<unsigned char>(memory, 5) == 0xAB && At<int>(memory, 8) == 0 && At<int>(memory, 0x5CC) == 0 && At<int>(memory, 0x5D0) == 0);
    for (int i = 0; i < 16; ++i) { char* pool = memory + 0x4C + 0x54 * i; CheckPool(pool, 0, 0, -1, fill); for (int k = 0x48; k < 0x54; k += 4) CHECK(At<int>(pool, k) == 0); CHECK(At<int>(memory, 0x0C + 4 * i) == fill && At<int>(memory, 0x58C + 4 * i) == 0); }
    CheckTable(memory, g_manager); g_managers = *(void***)memory; CHECK(At<void**>(memory, 0x4C) == At<void**>(memory, 0x538)); CheckTable(memory + 0x4C, g_pool); g_pools = At<void**>(memory, 0x4C);
    memory = Memory(0xAB); new (memory) CPreallocTexturePool; EXPECT("CResourceList::CResourceList0 "); CHECK(*(void***)memory == g_pools); CheckPool(memory, 0, 0, -1, fill); for (int k = 0x48; k < 0x54; k += 4) CHECK(At<int>(memory, k) == 0); CHECK(At<int>(memory, 0x54) == fill);   // 0x00A6A330
    memory = Memory(0xAB); new (memory) CManagedTextureData; EXPECT("CResource::CResource0 "); CheckData(memory, 0, 0); CHECK(At<int>(memory, 0x20) == 0 && At<int>(memory, 0x24) == 0); CheckTable(memory, g_data); g_datas = *(void***)memory;   // 0x00A69980
}
static void Pool()                                                                // 0x00A6A540
{
    char* pool = Memory(0); new (pool) CPreallocTexturePool; g_log[0] = 0; g_added = 0;
    ((CPreallocTexturePool*)pool)->Initialise(3, 4096, 2); CheckPool(pool, 2, 4096, 3, 0); char** first = At<char**>(pool, 0x48); CHECK(At<char**>(pool, 0x4C) - first == 2 && g_added == 2);
    for (int i = 0; i < 2; ++i) { CHECK(*(void***)first[i] == g_datas && g_list[i] == first[i]); CheckData(first[i], 4096, 3); CHECK(At<const void*>(first[i], 0x20) == g_textures[i]); }
    EXPECT("CResource::CResource- Texture CResourceList::AddResource0 CResource::CResource- Texture CResourceList::AddResource0 ");
    Item one(1), two(2); first[0] = (char*)&one; first[1] = (char*)&two; g_added = 0; ((CPreallocTexturePool*)pool)->Initialise(5, 64, 1);         // the second texture is released by the resize, the first one by its replacement
    first = At<char**>(pool, 0x48); CHECK(At<char**>(pool, 0x4C) - first == 1 && g_added == 1 && one.Count == 0 && two.Count == 1); CheckPool(pool, 1, 64, 5, 0); CheckData(first[0], 64, 5);
    EXPECT("CResource::CResource- Delete Texture CResourceList::AddResource0 ");
}
static void Fill(char* pool, Item* a, Item* b) { Item** list = (Item**)malloc(12); list[0] = a; list[1] = 0; list[2] = b; At<Item**>(pool, 0x48) = list; At<Item**>(pool, 0x4C) = At<Item**>(pool, 0x50) = list + 3; }
static void Destructors()
{
    for (int run = 0; run < 3; ++run) {                                           // 0x00A6A440 by itself, then 0x00A6C000 with both flags
        char* memory = Big(0); *(void***)memory = g_managers; At<char>(memory, 4) = 1; At<void*>(memory, 0x5D0) = g_blob; Item one(1), two(2), three(1); Fill(memory + 0x4C + 0x54 * 15, &one, &two); Fill(memory + 0x4C, &two, &three);
        if (run) CHECK((((Any*)memory)->*SlotOf(g_managers, 0))(run - 1) == memory); else ((CTextureManager*)memory)->CTextureManager::~CTextureManager();
        Want("Delete ", -1); for (int i = 15; i > 0; --i) { if (0x4C + 0x54 * i < 0x400) Want("CResourceList::~CResourceList", 0x4C + 0x54 * i); else Want("CResourceList::~CResourceList- ", -1); }
        Want("Delete Delete ", -1); Want("CResourceList::~CResourceList", 0x4C); Want("CBaseClassNonCopyable::~CBaseClassNonCopyable", 0); if (run == 2) Want("delete ", -1); CheckWant(__LINE__);
        CHECK(At<char>(memory, 4) == 0 && At<void*>(memory, 0x5D0) == 0 && one.Count == 0 && two.Count == 0 && three.Count == 0);
    }
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A6BFC0
        char* memory = Memory(0); *(void***)memory = g_pools; Item one(1), two(2); Fill(memory, &one, &two); CHECK((((Any*)memory)->*SlotOf(g_pools, 0))(flag) == memory && one.Count == 0 && two.Count == 1);
        if (flag) EXPECT("Delete CResourceList::~CResourceList0 delete "); else EXPECT("Delete CResourceList::~CResourceList0 ");
    }
    for (int run = 0; run < 4; ++run) {                                           // 0x00A6B590, which calls 0x00A6B5B0: the volume header, then the volume texture and the texture
        char* memory = Memory(0); *(void***)memory = g_datas; At<void*>(memory, 0x20) = At<void*>(memory, 0x28) = g_blob; At<void*>(memory, 0x24) = Info(run < 2 ? 1 : 2); long* kept = At<long*>(memory, 0x24); At<void*>(memory, 0x2C) = Info(1); At<void*>(memory, 0x38) = malloc(4);
        CHECK((((Any*)memory)->*SlotOf(g_datas, 0))(run & 1) == memory); if (run >= 2) CHECK(kept[0] == 1);
        Want(run < 2 ? "delete Release delete Release delete CResource::~CResource0 " : "delete Release delete CResource::~CResource0 ", -1); if (run & 1) Want("delete ", -1); CheckWant(__LINE__);
        CHECK(At<void*>(memory, 0x20) == 0 && At<void*>(memory, 0x24) == 0 && At<void*>(memory, 0x28) == 0 && At<void*>(memory, 0x2C) == 0);
    }
}
static void Test() { Constructors(); Pool(); Destructors(); }

int main()
{
    Test();
    printf(g_fails ? "00a6a540_TEST FAIL\n" : "00a6a540_TEST PASS\n");
    return g_fails ? 1 : 0;
}
