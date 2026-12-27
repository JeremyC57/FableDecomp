// Behaviour test for 0x00A5F430: CStreamingFontDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& info) -- makes room in the font table and puts a new entry there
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
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANKENTRY
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"
#include "engine/CStreamingFontDataBankEntry.h"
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
static unsigned long g_type, g_index;
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CStreamingFontDataBankEntry::~CStreamingFontDataBankEntry() { Whole("CStreamingFontDataBankEntry::~CStreamingFontDataBankEntry", this); }
bool CStreamingFontDataBankEntry::CanUnload() const { Log("CStreamingFontDataBankEntry::CanUnload", this); return false; }
bool CStreamingFontDataBankEntry::IsLoaded() const { Log("CStreamingFontDataBankEntry::IsLoaded", this); return false; }
void CBankFile::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& info) { CHECK(type == g_type && index == g_index && (void*)&info == (void*)g_blob); Log("CBankFile::NotifyEntryAdded", this); }
void CStreamingFontDataBankEntry::Unload() { Log("CStreamingFontDataBankEntry::Unload", this); }

struct Probe : CStreamingFontDataBank { Probe(); void Added(unsigned long type, unsigned long index) { CStreamingFontDataBank::NotifyEntryAdded(type, index, *(CArray<char>*)g_blob); } };      // reaches the protected functions; never constructed
static void Test()
{
    char* memory = Memory(0); Probe* bank = (Probe*)memory;
    for (unsigned long type = 0; type < 4; ++type) {
        unsigned long index = 2 + type; g_type = type; g_index = index; bank->Added(type, index); g_quiet = false;
        void** fonts = At<void**>(memory, 0x178); CHECK(At<void**>(memory, 0x17c) == fonts + index + 1 && fonts[0] == 0 && fonts[1] == 0);
        void* entry = fonts[index]; bool made = type < 3; CHECK((entry != 0) == made);
        if (made) { EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable- CBankFile::NotifyEntryAdded0 "); CHECK(At<long>(entry, 4) == 0 && At<long>(entry, 8) == 0 && At<void*>(entry, 12) == memory && At<unsigned long>(entry, 16) == index && At<unsigned long>(entry, 20) == type); }
        else EXPECT("CBankFile::NotifyEntryAdded0 ");
    }
    g_type = 9; g_index = 0; bank->Added(9, 0); CHECK(At<void**>(memory, 0x178)[0] == 0 && At<void**>(memory, 0x17c) == At<void**>(memory, 0x178) + 6);   // room enough already
}

int main()
{
    Test();
    printf(g_fails ? "00a5f430_TEST FAIL\n" : "00a5f430_TEST PASS\n");
    return g_fails ? 1 : 0;
}
