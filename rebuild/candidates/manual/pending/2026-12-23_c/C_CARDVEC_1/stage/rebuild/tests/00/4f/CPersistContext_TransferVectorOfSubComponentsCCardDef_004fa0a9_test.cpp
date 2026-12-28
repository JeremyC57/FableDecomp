// Behaviour test for 0x004FA0A9, CPersistContext::TransferVectorOfSubComponents<CCardDef>, linked with the row's object: a binary load reads the number of elements, resizes the vector
// with a default definition and transfers every element; every other mode writes the number and transfers every element. The base's constructor and destructor, the vector's resize
// and the streams' own functions are the test's.
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
static int Fail(const char* what, const char* want) { printf("FAIL %s: got '%s', wanted '%s'\n", what, g_log, want); return 1; }

struct Context { char before[0x18]; int mode; char between[8]; struct Input* load; struct Output* save; };        // Mode +0x18, the streams +0x24 and +0x28
struct Input { int first; unsigned position; int size; const unsigned char* source; unsigned chunk; int left; };  // CDataInputStream
struct Output { int nothing; };
static Context g_context; static Input g_input; static Output g_output;
struct Element { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void Transfer(Context* context); virtual void s19(); unsigned char body[0x44 - 4]; };                  // Transfer is slot 18
static Element g_elements[6];
void Element::Transfer(Context* context) { Note("transfer %d%s; ", (int)(this - g_elements), context == &g_context ? "" : " with another context"); }
#define SLOT(n) void Element::s##n() { Note("slot %d; ", n); }
SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(19)
struct Vector { Element* first; Element* last; Element* end; };
static Vector g_vector;

static void* g_base; static jmp_buf g_back; static bool g_leave;
extern "C" int g_table;                                                 // CCardDef's class table
#pragma comment(linker, "/alternatename:_g_table=??_7CCardDef@@6B@")
extern "C" void* __fastcall MakeBase(void* self) { g_base = self; *(void**)self = 0; Note("base made; "); return self; }
extern "C" void __fastcall EndBase(void* self) { Note(self == g_base ? "base gone; " : "another base gone; "); }
extern "C" void __fastcall CheckCRC(Context* self, int, const char* name) { Note(self == &g_context && *name == 0 ? "check; " : "another check; "); }
extern "C" void __fastcall Write(Output* self, int, long value) { Note(self == &g_output ? "write %ld; " : "write %ld elsewhere; ", value); }
extern "C" void __fastcall Overflow(Input* self, int, unsigned char* to, long size) { int value = 2; Note(self == &g_input ? "overflow %ld; " : "overflow %ld elsewhere; ", size); memcpy(to, &value, 4); }
extern "C" void __fastcall Resize(Vector* self, int, unsigned n, void** value)
{
    if (g_leave) longjmp(g_back, 1);                                    // nothing was read: the number is not set
    Note("resize %d%s; ", (int)n, self == &g_vector && value == g_base && *value == &g_table ? "" : " with something else"); self->last = self->first + n;
}
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@Write@12")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@CheckCRC@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEXIABVCCardDef@@@Z=@Resize@16")
// The other functions that CCardDef's class table names do not run here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CCardDef@@UAEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Copy@CCardDef@@UAEXPBVCDefClassBase@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Transfer@CCardDef@@UAEXAAVCPersistContext@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_NotReached")

extern "C" void __fastcall Transfer(Context* self, int, Vector* value);
#pragma comment(linker, "/alternatename:@Transfer@12=??$TransferVectorOfSubComponents@VCCardDef@@@CPersistContext@@QAEXAAV?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@@Z")

static bool Save(int mode, int n, const char* want)
{
    memset(&g_context, 0x5a, sizeof g_context); g_context.mode = mode; g_context.load = 0; g_context.save = &g_output;
    g_vector.first = g_elements; g_vector.last = g_elements + n; g_vector.end = g_elements + 6; g_log[0] = 0;
    Transfer(&g_context, 0, &g_vector);
    return strcmp(g_log, want) == 0 && g_vector.first == g_elements && g_vector.last == g_elements + n;
}
static bool Load(unsigned position, int left, int number, const char* want, unsigned positionAfter, int used)
{
    unsigned char bytes[16]; memset(bytes, 0x77, sizeof bytes); memcpy(bytes, &number, 4);
    memset(&g_context, 0x5a, sizeof g_context); g_context.mode = 2; g_context.load = &g_input; g_context.save = 0;
    g_input.first = 11; g_input.position = position; g_input.size = 12; g_input.source = bytes; g_input.chunk = 13; g_input.left = left;
    g_vector.first = g_elements; g_vector.last = g_elements + 5; g_vector.end = g_elements + 6; g_log[0] = 0;
    if (setjmp(g_back) == 0) Transfer(&g_context, 0, &g_vector);
    return strcmp(g_log, want) == 0 && g_input.first == 11 && g_input.position == positionAfter && g_input.size == 12 && g_input.source == bytes + used && g_input.chunk == 13 && g_input.left == left - used;
}

int main()
{
    static const char three[] = "check; write 3; transfer 0; transfer 1; transfer 2; ";
    static const int modes[] = { 0, 1, 3, 4, 5, 6 }; int i;
    for (i = 0; i < 6; ++i) if (!Save(modes[i], 3, three)) return Fail("save of three", three);
    if (!Save(3, 1, "check; write 1; transfer 0; ")) return Fail("save of one", "");
    if (!Save(3, 0, "check; write 0; ")) return Fail("save of none", "");
    static const char two[] = "check; base made; resize 2; base gone; transfer 0; transfer 1; ", four[] = "check; base made; resize 4; base gone; transfer 0; transfer 1; transfer 2; transfer 3; ";
    if (!Load(100, 16, 2, two, 104, 4)) return Fail("load of two", two);
    if (!Load(100, 4, 4, four, 104, 4)) return Fail("load of four, the last bytes of the chunk", four);
    if (!Load(0x7ffffffb, 9, 2, two, 0x7fffffff, 4)) return Fail("load at the last place", two);
    if (!Load(100, 8, 0, "check; base made; resize 0; base gone; ", 104, 4)) return Fail("load of none", "");
    if (!Load(100, 8, -1, "check; base made; resize -1; base gone; ", 104, 4)) return Fail("load of a number below 0", "");
    if (!Load(100, 3, 3, "check; overflow 4; base made; resize 2; base gone; transfer 0; transfer 1; ", 100, 0)) return Fail("load over the chunk's end", "");
    g_leave = true;                                                     // a place behind 0x7fffffff: nothing is read
    if (!Load(0x7ffffffc, 9, 2, "check; base made; ", 0x7ffffffc, 0) || !Load(0xfffffff0u, 3, 2, "check; base made; ", 0xfffffff0u, 0)) return Fail("load behind the last place", "");
    printf("004fa0a9_TEST PASS\n");
    return 0;
}
