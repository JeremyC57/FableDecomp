// Behaviour test for 0x00405350: NUISystem::CIME::LoadIMESettings(context) -- every setting of the input-method window, read by name with its default
// Order, name, place and default of the 20 transfers; what the context answers is what the object holds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$Transfer@E@CPersistContext@@QAEXPBDAAEABE@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }
static int g_strings;
extern "C" void* __fastcall MakeString(const char** self, void*, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall FreeString(const char** self) { CHECK(*self != 0); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")

extern "C" void __fastcall Function(void* context);
#pragma comment(linker, "/alternatename:@Function@4=?LoadIMESettings@CIME@NUISystem@@SIXAAVCPersistContext@@@Z")
extern "C" { unsigned char g_ime[0x54]; }
#pragma comment(linker, "/alternatename:?gIME@@3VCIME@NUISystem@@A=_g_ime")
static char g_context[4]; static int g_answer;
extern "C" void __fastcall TransferByte(void* context, void*, const char* name, unsigned char* value, unsigned char fallback) { CHECK(context == g_context); LogF("%s:%x:%x", name, value - g_ime, fallback); *value = (unsigned char)++g_answer; }
extern "C" void __fastcall TransferBool(void* context, void*, const char* name, bool* value, bool fallback) { CHECK(context == g_context); LogF("%s:%x:%s", name, (unsigned char*)value - g_ime, fallback ? "yes" : "no"); *value = g_answer++ & 1; }
extern "C" unsigned long __fastcall TransferColour(void* context, const char** token, unsigned long fallback) { CHECK(context == g_context && g_strings == 1); LogF("%s=%lx", *token, fallback); return 0x01010100 + ++g_answer; }
class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& fallback); };
template<> void CPersistContext::Transfer<unsigned char>(const char* name, unsigned char& value, const unsigned char& fallback) { TransferByte(this, 0, name, &value, fallback); }
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& fallback) { CHECK(*(const unsigned char*)&fallback <= 1); TransferBool(this, 0, name, &value, fallback); }
#pragma comment(linker, "/alternatename:?TransferIMEColour@@YIKAAVCPersistContext@@ABVCCharString@@K@Z=@TransferColour@12")
int main()
{
    memset(g_ime, 0x5A, sizeof g_ime); (FillStack(), Function)(g_context); CHECK(g_strings == 0 && g_answer == 20);
    EXPECT("SymbolHeight:18:18 SymbolTranslucence:19:a0 SymbolPlacement:1a:0 CompTranslucence:40:80 CaretWidth:48:2 CaretYMargin:49:1 SymbolColor=0 SymbolColorOff=404040 SymbolColorText=ff000000 CandColorBase=ffffffff CandColorBorder=ff000000 CandColorText=0 CandColorInput=ffff00 CandColorTargetConv=ff CandColorConverted=ff00 CandColorTargetNotConv=ff0000 CandColorInputErr=ff0000 CandColorText=0 CancelOnOKClick:50:yes EnableIME:0:no ");
    unsigned char want[0x54]; memset(want, 0x5A, sizeof want); static const int bytes[6] = { 0x18, 0x19, 0x1A, 0x40, 0x48, 0x49 }; int i; for (i = 0; i < 6; ++i) want[bytes[i]] = (unsigned char)(i + 1);
    static const int colours[12] = { 0x0C, 0x10, 0x14, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x28 }; for (i = 0; i < 12; ++i) At<unsigned long>(want, colours[i]) = 0x01010107 + i;            // the text colour is read twice, the second answer stays
    want[0x50] = 0; want[0] = 1; CHECK(!memcmp(g_ime, want, sizeof want));
    printf(g_fails ? "00405350_TEST FAIL\n" : "00405350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
