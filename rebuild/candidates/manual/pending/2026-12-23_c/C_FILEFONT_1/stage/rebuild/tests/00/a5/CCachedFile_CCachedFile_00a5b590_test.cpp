// Behaviour test for 0x00A5B590: CCachedFile::CCachedFile(long) -- a closed file with a buffer of the given size, filled with zeros
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CAFile.h"
#include "engine/CFileInformation.h"
class CCachedFile : public CAFile {                                                // as engine/CCachedFile.h, with every special member declared only
public:
    CCachedFile(const CCachedFile&); CCachedFile(long); virtual ~CCachedFile();
    virtual void Open(const CWideString&, FileAccessType, unsigned long); virtual void Close(); virtual void Read(void*, long, CASuspendableProcess*); virtual void Write(const void*, long, CASuspendableProcess*);
    virtual void SetPosition(long); virtual void MovePosition(long); virtual long GetPosition() const; virtual void SetLength(long); virtual long GetLength() const; virtual bool IsOpen() const;
    virtual CWideString GetPathname() const; virtual CAFile* Clone() const;
    char Body[0x24];
private: void Copy(const CCachedFile&);
};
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
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CWideString::CWideString(const CWideString&) { *(void**)this = 0; }
CWideString::CWideString() : PStringData(0) { Log("CWideString::CWideString", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCachedFile::~CCachedFile() { Whole("CCachedFile::~CCachedFile", this); }
CAFile * CCachedFile::Clone() const { Log("CCachedFile::Clone", this); return 0; }
void CCachedFile::Close() { Log("CCachedFile::Close", this); }
long CAFile::GetAlignment() const { Log("CAFile::GetAlignment", this); return 0; }
CFileInformation CAFile::GetFileInformation() { Log("CAFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
long CCachedFile::GetLength() const { Log("CCachedFile::GetLength", this); return 0; }
CWideString CCachedFile::GetPathname() const { Log("CCachedFile::GetPathname", this); return *(const CWideString*)g_blob; }
long CCachedFile::GetPosition() const { Log("CCachedFile::GetPosition", this); return 0; }
bool CAFile::IsIOFinished() const { Log("CAFile::IsIOFinished", this); return false; }
bool CCachedFile::IsOpen() const { Log("CCachedFile::IsOpen", this); return false; }
void CCachedFile::MovePosition(long) { Log("CCachedFile::MovePosition", this); }
void CCachedFile::Open(CWideString const &, FileAccessType, unsigned long) { Log("CCachedFile::Open", this); }
void CCachedFile::Read(void *, long, CASuspendableProcess *) { Log("CCachedFile::Read", this); }
void CCachedFile::SetLength(long) { Log("CCachedFile::SetLength", this); }
void CCachedFile::SetPosition(long) { Log("CCachedFile::SetPosition", this); }
void CCachedFile::Write(void const *, long, CASuspendableProcess *) { Log("CCachedFile::Write", this); }

static const Slot g_slots[] = {                       // class table 0x012724D4 of Fable.exe
    { 1, 3, "CCachedFile::Open" },
    { 2, 0, "CCachedFile::Close" },
    { 3, 3, "CCachedFile::Read" },
    { 4, 3, "CCachedFile::Write" },
    { 5, 1, "CCachedFile::SetPosition" },
    { 6, 1, "CCachedFile::MovePosition" },
    { 7, 0, "CCachedFile::GetPosition" },
    { 8, 1, "CCachedFile::SetLength" },
    { 9, 0, "CCachedFile::GetLength" },
    { 10, 0, "CCachedFile::IsOpen" },
    { 11, 1, "CCachedFile::GetPathname" },
    { 12, 0, "CAFile::IsIOFinished" },
    { 13, 0, "CAFile::GetAlignment" },
    { 14, 0, "CCachedFile::Clone" },
    { 15, 1, "CAFile::GetFileInformation" },
    { 0, 0, 0 } };
static void Test()
{
    CHECK(sizeof(CCachedFile) == 0x28); static const long sizes[] = { 0, 1, 7, 4096 }; void** table = 0; char* memory = 0;
    for (int i = 0; i < 4; ++i) {
        memory = Memory(0xAB); new (memory) CCachedFile(sizes[i]); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 CWideString::CWideString18 "); table = *(void***)memory;
        CHECK(At<int>(memory, 4) == (int)0xABABABAB && At<int>(memory, 8) == 0 && At<int>(memory, 0x18) == 0 && At<int>(memory, 0x1C) == 0 && At<int>(memory, 0x20) == 0 && At<short>(memory, 0x24) == 0 && At<short>(memory, 0x26) == (short)0xABAB);
        unsigned char* first = At<unsigned char*>(memory, 0xC); CHECK(At<unsigned char*>(memory, 0x10) - first == sizes[i] && At<unsigned char*>(memory, 0x14) - first == sizes[i]); for (long k = 0; k < sizes[i]; ++k) CHECK(first[k] == 0);
    }
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // slot 0: the deleting destructor 0x00826420 calls ~CCachedFile 0x00826380
        *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("CCachedFile::~CCachedFile0 delete "); else EXPECT("CCachedFile::~CCachedFile0 ");
    }
    *(void***)memory = table; CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00a5b590_TEST FAIL\n" : "00a5b590_TEST PASS\n");
    return g_fails ? 1 : 0;
}
