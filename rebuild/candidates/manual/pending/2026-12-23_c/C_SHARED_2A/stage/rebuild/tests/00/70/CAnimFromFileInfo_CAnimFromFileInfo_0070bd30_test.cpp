// Behaviour test for 0x0070BD30: CAnimFromFileInfo::CAnimFromFileInfo()
// It links the row's own object. Expected from the code of Fable.exe: the byte at +0 and the three floats at +8, +0Ch and +10h are zero, the path name at +4 is made from an empty text;
// the three bytes behind the first and the count at +14h are left alone; the object itself is given back.
#include <stdio.h>
#include <string.h>
static int g_fails, g_names;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_memory[0x40]; static unsigned char g_before[0x40];
class CWideString { public: const unsigned short* Data; CWideString(const unsigned short* text); };
CWideString::CWideString(const unsigned short* text)
{
    ++g_names;
    CHECK((unsigned char*)this == g_memory + 0x10 + 4);
    CHECK(text != 0 && text[0] == 0);
    Data = (const unsigned short*)0x12345678;
}
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??0CAnimFromFileInfo@@QAE@XZ")
int main()
{
    static const unsigned char fill[3] = { 0xAB, 0xFF, 0x01 };
    for (int f = 0; f < 3; ++f)
    {
        memset(g_memory, fill[f], sizeof g_memory); memcpy(g_before, g_memory, sizeof g_before); g_names = 0;
        unsigned char* object = g_memory + 0x10;
        CHECK(Function(object) == object);
        CHECK(g_names == 1);
        g_before[0x10] = 0; memset(g_before + 0x10 + 8, 0, 12); { unsigned name = 0x12345678; memcpy(g_before + 0x10 + 4, &name, 4); }
        for (int i = 0; i < (int)sizeof g_memory; ++i) if (g_memory[i] != g_before[i]) { ++g_fails; printf("byte %+d: %02X, expected %02X\n", i - 0x10, g_memory[i], g_before[i]); }
    }
    printf(g_fails ? "0070bd30_TEST FAIL\n" : "0070bd30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
