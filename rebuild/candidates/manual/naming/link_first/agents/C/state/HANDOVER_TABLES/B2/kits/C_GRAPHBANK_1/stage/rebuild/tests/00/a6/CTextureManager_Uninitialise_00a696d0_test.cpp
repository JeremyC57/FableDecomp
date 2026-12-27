// Behaviour test for 0x00A696D0: CTextureManager::Uninitialise() -- drops the pointer to the texture buffer and clears the flag Initialised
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
static char g_big[0x5D4]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CResource::CResource() { }
CResourceList::CResourceList() { Log("CResourceList::CResourceList", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CFailedAllocationHandler::~CFailedAllocationHandler() { Log("CFailedAllocationHandler::~CFailedAllocationHandler", this); }
CResource::~CResource() { }
CResourceList::~CResourceList() { }
void CResourceList::AddResource(CResource &) { Log("CResourceList::AddResource", this); }
bool CResource::CanAbortResourceLoad(long) const { Log("CResource::CanAbortResourceLoad", this); return false; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
unsigned long CResource::GetDebugMemoryInUse() const { Log("CResource::GetDebugMemoryInUse", this); return 0; }
unsigned long CResource::GetUnloadableMemory() const { Log("CResource::GetUnloadableMemory", this); return 0; }
bool CResourceList::HandleFailedAllocation(unsigned long) { Log("CResourceList::HandleFailedAllocation", this); return false; }
bool CResource::IsResourceLoaded() const { Log("CResource::IsResourceLoaded", this); return false; }
void CResource::OnResourceLoadAborted() { Log("CResource::OnResourceLoadAborted", this); }
void CResource::OnResourceLoaded() { Log("CResource::OnResourceLoaded", this); }
template<> void CCountedPointer<CTexture>::Reset(CTexture *) { Log("CCountedPointer<CTexture>::Reset", this); }
void CResource::ResetDebugMemoryInUse() { Log("CResource::ResetDebugMemoryInUse", this); }
bool CResource::UnloadResource() { Log("CResource::UnloadResource", this); return false; }

static void Test()
{
    CTextureManager* manager = (CTextureManager*)Big(0xAB); char* memory = (char*)manager;
    for (int run = 0; run < 3; ++run) {                                           // with a buffer, without one, and once more when nothing is initialised
        At<unsigned char>(memory, 4) = run == 2 ? 0 : 1; At<void*>(memory, 0x5D0) = run ? 0 : g_blob; At<int>(memory, 0x5CC) = 77;
        manager->Uninitialise(); EXPECT("");
        CHECK(At<unsigned char>(memory, 4) == 0 && At<void*>(memory, 0x5D0) == 0 && At<int>(memory, 0x5CC) == 77);
        for (int i = 0; i < 0x5D4; ++i) if (i != 4 && i < 0x5CC) CHECK((unsigned char)memory[i] == 0xAB);      // the table, the pools and the counters stay
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a696d0_TEST FAIL\n" : "00a696d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
