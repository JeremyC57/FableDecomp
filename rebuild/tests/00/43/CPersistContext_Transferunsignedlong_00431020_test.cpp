// Behaviour test for 0x00431020 CPersistContext::Transfer<unsigned long>(unsigned long&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@write_value@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@?$CPersistTraits@K@@QAEXAAVCMemoryDataInputStream@@AAK@Z=@value_in@16")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@check_crc@12")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static char g_log[16]; static int g_l, g_bad; static void Log(char c) { if (g_l < 15) g_log[g_l++] = c; g_log[g_l] = 0; }
typedef unsigned long Value; class CPersistContext { public: template<class T> void Transfer(T& value); };
static unsigned long g_context[16]; static struct { Value before, value, after; } g_v; static int g_load, g_save; static Value g_out;
extern "C" void __fastcall check_crc(void* t, void*, const char* name) { Log('c'); if (t != g_context || *name) ++g_bad; }
extern "C" void __fastcall value_in(const Value* traits, void*, void* stream, Value* v) { Log('i'); if (stream != &g_load || v != &g_v.value || *traits != 0) ++g_bad; *v = 4321UL; }   // the default value in the traits object is zero
extern "C" void __fastcall write_value(void* t, void*, int v) { Log('o'); if (t != &g_save) ++g_bad; g_out = (Value)v; }

int main()
{
    static const Value values[] = { 0, 1, 1234, (Value)0x80000001 };
    for (int k = 0; k < (int)(sizeof values / sizeof values[0]); ++k) for (int mode = 0; mode < 6; ++mode) {
        ++g_case; for (int i = 0; i < 16; ++i) g_context[i] = 0x33330000 + i; g_context[0x18 / 4] = mode; g_context[0x24 / 4] = (unsigned long)&g_load; g_context[0x28 / 4] = (unsigned long)&g_save; g_v.before = g_v.after = (Value)1; g_v.value = values[k]; g_l = g_bad = 0; g_out = (Value)!values[k];
        ((CPersistContext*)g_context)->Transfer(g_v.value);
        CHECK(strcmp(g_log, mode == 2 ? "ci" : mode == 3 ? "co" : "c") == 0 && g_bad == 0 && g_v.value == (mode == 2 ? (Value)4321UL : values[k]) && g_out == (mode == 3 ? values[k] : (Value)!values[k]) && g_v.before == (Value)1 && g_v.after == (Value)1);
    }
    puts("00431020_TEST PASS");
    return 0;
}
