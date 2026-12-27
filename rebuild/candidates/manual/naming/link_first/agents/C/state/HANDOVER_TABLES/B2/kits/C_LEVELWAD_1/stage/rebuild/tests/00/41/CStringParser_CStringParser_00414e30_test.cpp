// Behaviour test for 0x00414E30: CStringParser::CStringParser(const char*, error function, const CCharString&, long) -- a parser on a text, with its error function, the name of the file and the first line's number
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
class CBaseClass { public: CBaseClass(); virtual ~CBaseClass(); };
class CCharString { public: CCharString(); ~CCharString(); void* PStringData; };
class CStringParserCommentBoundaries;
namespace std { template<class T> class allocator; template<class T, class A> class _List_base { public: ~_List_base(); }; }
class CStringParser : public CBaseClass { public: CStringParser(const char*, void (__fastcall*)(const CCharString&), const CCharString&, long); void Init(const char*, void (__fastcall*)(const CCharString&), const CCharString&, long); char Body[0x24]; };   // as engine/CStringParser.h, without the bodies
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
static void __fastcall Callback(const CCharString&) { }
static const char* g_text; static void (__fastcall* g_callback)(const CCharString&); static const void* g_name; static long g_line; static const void* g_this;
// Stand-ins.
CBaseClass::CBaseClass() { }
CCharString::CCharString() : PStringData(0) { Log("CCharString::CCharString", this); }
CBaseClass::~CBaseClass() { Log("~Base", this); }
CCharString::~CCharString() { Log("~String", this); }
void CStringParser::Init(const char* text, void (__fastcall* callback)(const CCharString&), const CCharString& name, long line) { g_this = this; g_text = text; g_callback = callback; g_name = &name; g_line = line; strcat(g_log, "Init "); }
template<> std::_List_base<CStringParserCommentBoundaries, std::allocator<CStringParserCommentBoundaries> >::~_List_base() { Log("List", this); }

static void Test()
{
    char* memory = Memory(0xAB); static const char name[] = "file"; const void* text = name;
    new (memory) CStringParser("text", Callback, *(const CCharString*)&text, 77);
    EXPECT("CCharString::CCharStringc CCharString::CCharString10 Init "); CHECK(g_text && strcmp(g_text, "text") == 0 && g_callback == Callback && g_name == &text && g_line == 77 && g_this == memory);
    void** node = At<void**>(memory, 0x14); CHECK(node && node[0] == node && node[1] == node);            // no comments yet
    CHECK(At<int>(memory, 4) == (int)0xABABABAB && At<int>(memory, 8) == (int)0xABABABAB); for (int i = 0x18; i < 0x28; i += 4) CHECK(At<int>(memory, i) == (int)0xABABABAB);   // Init sets the rest
    void** table = *(void***)memory; union { void* at; void* (Any::*call)(unsigned int); } gone; gone.at = table[0];
    for (unsigned int flag = 0; flag < 2; ++flag) { CHECK((((Any*)memory)->*gone.call)(flag) == memory); if (flag) EXPECT("List14 ~String10 ~Stringc ~Base0 delete "); else EXPECT("List14 ~String10 ~Stringc ~Base0 "); }
}

int main()
{
    Test();
    printf(g_fails ? "00414e30_TEST FAIL\n" : "00414e30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
