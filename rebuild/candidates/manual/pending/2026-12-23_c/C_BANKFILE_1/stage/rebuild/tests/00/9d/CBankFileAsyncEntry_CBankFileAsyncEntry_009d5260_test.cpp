// Behaviour test for 0x009D5260: CBankFileAsyncEntry::CBankFileAsyncEntry(CBankFileAsync& bank_file, unsigned long index) -- one entry of a bank, with its size rounded up as the bank stores it
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CBANKFILEASYNC_CREATEENTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILE_ALIGN
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_INLINE_DTOR
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/CBankFileAsyncEntry.h"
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
CCountedPointer<CBankFileAsyncEntry> CBankFileAsync::CreateEntry(unsigned long index)     // a friend of the class: its constructor is private
{ ((CBankFileAsyncEntry*)g_obj)->CBankFileAsyncEntry::CBankFileAsyncEntry(*this, index); return CCountedPointer<CBankFileAsyncEntry>(); }
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
unsigned long CBankFile::Align(unsigned long size) const { CHECK((void*)this == (void*)g_blob && size == 0x123); Log("Align", this); return 0x200; }
template<> void __fastcall CCountedPointer<CBankFileAsyncEntry>::DeleteData(void*) { CHECK(false); }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { CHECK((void*)this == (void*)g_blob && index == 7); Log("Size", this); return 0x123; }

static void Test()
{
    char* memory = Memory(0xAB); { CCountedPointer<CBankFileAsyncEntry> none = ((CBankFileAsync*)g_blob)->CreateEntry(7); }
    EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 Size- Align- ");
    CHECK(At<void*>(memory, 4) == g_blob && At<long>(memory, 8) == 7 && At<long>(memory, 12) == 0x200 && At<unsigned long>(memory, 16) == 0xABABABAB);
    // The only slot of the class table is the deleting destructor.
    union { void* at; void* (Any::*call)(unsigned int); } slot; slot.at = At<void**>(memory, 0)[0];
    CHECK((((Any*)memory)->*slot.call)(0) == memory); EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    CHECK((((Any*)memory)->*slot.call)(1) == memory); EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete ");
}

int main()
{
    Test();
    printf(g_fails ? "009d5260_TEST FAIL\n" : "009d5260_TEST PASS\n");
    return g_fails ? 1 : 0;
}
