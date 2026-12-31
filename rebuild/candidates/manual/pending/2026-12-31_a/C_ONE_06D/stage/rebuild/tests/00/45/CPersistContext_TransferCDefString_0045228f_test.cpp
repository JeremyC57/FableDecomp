// Behaviour test for 0x0045228F CPersistContext::Transfer<CDefString>(CDefString&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@write_long@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=@string_in@12")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@check_crc@12")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static char g_log[16]; static int g_l, g_bad; static void Log(char c) { if (g_l < 15) g_log[g_l++] = c; g_log[g_l] = 0; }
class CDefString { public: long position; long after; }; class CPersistContext { public: template<class T> void Transfer(T& value); };
static unsigned long g_context[16]; static CDefString g_value; static int g_load, g_save;
extern "C" void __fastcall check_crc(void* t, void*, const char* name) { Log('c'); if (t != g_context || *name) ++g_bad; }
extern "C" void __fastcall string_in(void* t, void*, void* stream) { Log('i'); if (t != &g_value || stream != &g_load) ++g_bad; g_value.position = 4321; }
extern "C" void __fastcall write_long(void* t, void*, long v) { Log('o'); if (t != &g_save || v != 1234) ++g_bad; }

int main()
{
    for (int mode = 0; mode < 6; ++mode) {
        ++g_case; for (int i = 0; i < 16; ++i) g_context[i] = 0x33330000 + i; g_context[0x18 / 4] = mode; g_context[0x24 / 4] = (unsigned long)&g_load; g_context[0x28 / 4] = (unsigned long)&g_save; g_value.position = 1234; g_value.after = 99; g_l = g_bad = 0;
        ((CPersistContext*)g_context)->Transfer(g_value);
        CHECK(strcmp(g_log, mode == 2 ? "ci" : mode == 3 ? "co" : "c") == 0 && g_bad == 0 && g_value.position == (mode == 2 ? 4321 : 1234) && g_value.after == 99);
    }
    puts("CEngineLightingManager_0045228f_TEST PASS");
    return 0;
}
