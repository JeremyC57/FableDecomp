// Behaviour test for 0x00A39DF0: CWADFile::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CWADFile, then operator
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
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CWADFILE
#define FABLE_RETAIL_CWADFILE_CTORS
#include "engine/CWADBank.h"
#include "engine/CWADFile.h"
#include "engine/CDateAndTime.h"
#include "engine/CFileInformation.h"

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
static void* g_file;
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CWideString::CWideString(const CWideString&) { *(void**)this = 0; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
void CWADFile::Close() { Log("CWADFile::Close", this); }
long CAFile::GetAlignment() const { Log("CAFile::GetAlignment", this); return 0; }
long CWADFile::GetAlignment() const { Log("CWADFile::GetAlignment", this); return 0; }
CFileInformation CAFile::GetFileInformation() { Log("CAFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
CFileInformation CWADFile::GetFileInformation() { Log("CWADFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
long CWADFile::GetLength() const { Log("CWADFile::GetLength", this); return 0; }
CWideString CWADFile::GetPathname() const { Log("CWADFile::GetPathname", this); return *(const CWideString*)g_blob; }
void CWADFile::InternalOpen(const CWideString& name, FileAccessType access, unsigned long flags)
{
    CHECK((void*)&name == g_blob + 8 && access == 2 && flags == 0x55 && Bank == (CBankFileAsync*)g_blob); g_file = this; Index = 77; strcat(g_log, "InternalOpen ");
}
bool CAFile::IsIOFinished() const { Log("CAFile::IsIOFinished", this); return false; }
bool CWADFile::IsIOFinished() const { Log("CWADFile::IsIOFinished", this); return false; }
bool CWADFile::IsOpen() const { Log("CWADFile::IsOpen", this); return false; }
void CWADFile::MovePosition(long) { Log("CWADFile::MovePosition", this); }
void CWADFile::Read(void *, long, CASuspendableProcess *) { Log("CWADFile::Read", this); }
void CWADFile::SetLength(long) { Log("CWADFile::SetLength", this); }
void CWADFile::SetPosition(long) { Log("CWADFile::SetPosition", this); }
void CWADFile::Write(void const *, long, CASuspendableProcess *) { Log("CWADFile::Write", this); }

static const Slot g_slots[] = {                       // class table 0x0129CF8C of Fable.exe
    { 2, 0, "CWADFile::Close" },
    { 3, 3, "CWADFile::Read" },
    { 4, 3, "CWADFile::Write" },
    { 5, 1, "CWADFile::SetPosition" },
    { 6, 1, "CWADFile::MovePosition" },
    { 8, 1, "CWADFile::SetLength" },
    { 9, 0, "CWADFile::GetLength" },
    { 10, 0, "CWADFile::IsOpen" },
    { 11, 1, "CWADFile::GetPathname" },
    { 12, 0, "CWADFile::IsIOFinished" },
    { 13, 0, "CWADFile::GetAlignment" },
    { 15, 1, "CWADFile::GetFileInformation" },
    { 0, 0, 0 } };
static void Test()
{
    CWADBank& bank = *(CWADBank*)g_blob; const CWideString& name = *(const CWideString*)(g_blob + 8);
    char* memory = Memory(0xAB); new (memory) CWADFile(bank); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 ");      // 0x00A39B40
    CHECK(At<void*>(memory, 4) == g_blob && At<int>(memory, 8) == 0 && At<int>(memory, 0xC) == 0 && At<int>(memory, 0x10) == (int)0xABABABAB); void** table = *(void***)memory;
    memory = Memory(0xAB); new (memory) CWADFile(bank, name, (FileAccessType)2, 0x55); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 InternalOpen ");   // 0x00A39D80
    CHECK(At<void*>(memory, 4) == g_blob && At<int>(memory, 8) == 77 && At<int>(memory, 0xC) == 0 && *(void***)memory == table && g_file == memory);
    g_file = 0; At<int>(memory, 8) = 5; ((CAFile*)memory)->Open(name, (FileAccessType)2, 0x55); EXPECT("InternalOpen "); CHECK(g_file == memory && At<int>(memory, 8) == 77);      // 0x00A39DC0
    At<int>(memory, 0xC) = 1234; CHECK(((CAFile*)memory)->GetPosition() == 1234);         // 0x00A39C10
    char other[16]; memset(other, 0xCD, sizeof other); new (other) CWADFile(*(const CWADFile*)memory); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable- "); CHECK(memcmp(other, memory, 16) == 0);   // 0x00A39B70
    char* clone = (char*)((CAFile*)memory)->Clone(); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable- "); CHECK(clone && clone != memory && memcmp(clone, memory, 16) == 0);   // 0x00A39C80
    CheckTable(memory, g_slots);
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A39DF0
        *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a39df0_TEST FAIL\n" : "CLandscapeBackgroundPatch_00a39df0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
