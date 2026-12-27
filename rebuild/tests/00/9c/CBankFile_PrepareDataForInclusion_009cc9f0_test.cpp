// Behaviour test for 0x009CC9F0: CBankFile::PrepareDataForInclusion(unsigned long id, const CArray<CCharString>& source_files, unsigned long entry_type,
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
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CBankFile.h"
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
static char g_order[64], g_bytes[16]; static unsigned long g_got; static void* g_names;
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CWideString::CWideString(const CWideString&) : PStringData(0) { }
CWideString::CWideString() : PStringData(0) { Log("CWideString::CWideString", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CWideString::~CWideString() { Log("CWideString::~CWideString", this); }
CAFile * CDiskFileWin32::Clone() const { Log("CDiskFileWin32::Clone", this); return 0; }
void CDiskFileWin32::Close() { if (Opened) strcat(g_order, "close "); Opened = false; }
long CAFile::GetAlignment() const { Log("CAFile::GetAlignment", this); return 0; }
CFileInformation CAFile::GetFileInformation() { Log("CAFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
CFileInformation CDiskFileWin32::GetFileInformation() { Log("CDiskFileWin32::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
CWideString CDiskFileWin32::GetPathname() const { Log("CDiskFileWin32::GetPathname", this); return *(const CWideString*)g_blob; }
long CDiskFileWin32::GetPosition() const { Log("CDiskFileWin32::GetPosition", this); return 0; }
bool CAFile::IsIOFinished() const { Log("CAFile::IsIOFinished", this); return false; }
bool CDiskFileWin32::IsOpen() const { Log("CDiskFileWin32::IsOpen", this); return false; }
void CDiskFileWin32::MovePosition(long) { Log("CDiskFileWin32::MovePosition", this); }
void CDiskFileWin32::Open(const CWideString&, FileAccessType access, unsigned long flags) { CHECK(access == FILE_ACCESS_READ && flags == 4); strcat(g_order, "open "); Length = 5; Opened = true; }
void CDiskFileWin32::Read(void* bytes, long size, CASuspendableProcess* process) { CHECK(size == 5 && process == 0); strcat(g_order, "read "); memcpy(bytes, "hello", 5); }
void CDiskFileWin32::SetLength(long) { Log("CDiskFileWin32::SetLength", this); }
void CDiskFileWin32::SetPosition(long) { Log("CDiskFileWin32::SetPosition", this); }
CWideString CCharString::ToWideString() const { CHECK((void*)this == g_names); strcat(g_order, "name "); return *(const CWideString*)g_blob; }
void CDiskFileWin32::Write(void const *, long, CASuspendableProcess *) { Log("CDiskFileWin32::Write", this); }

struct Stream { virtual void v0() { } virtual void v1() { } virtual void v2() { } virtual void v3() { } virtual void Write(const void* bytes, unsigned long size) { strcat(g_order, "write "); g_got = size; memcpy(g_bytes, bytes, size < 16 ? size : 16); } };
struct Probe : CBankFile { Probe(); void Run(CArray<CCharString>& files, const CCountedPointer<CBankStateBlock>& state, CDataOutputStream& data) { CBankFile::PrepareDataForInclusion(0, files, 0, state, data, *(CDataOutputStream*)0); } };      // reaches the protected functions; never constructed
static void Test()
{
    static void* names[2] = { g_blob, g_blob + 8 }; void* files[3] = { names, names + 2, names + 2 }; Stream stream; g_got = 0;
    static double room; CCountedPointer<CBankStateBlock>& state = *(CCountedPointer<CBankStateBlock>*)&room;
    Probe* bank = (Probe*)Memory(0); state.Info = (CCPPointerInfo*)Info(1); g_names = names;
    bank->Run(*(CArray<CCharString>*)files, state, *(CDataOutputStream*)&stream);
    CHECK(g_got == 5 && memcmp(g_bytes, "hello", 5) == 0 && state.Info->RefCount == 1);
    CHECK(strcmp(g_order, "name open read write close ") == 0);
}

int main()
{
    Test();
    printf(g_fails ? "009cc9f0_TEST FAIL\n" : "009cc9f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
