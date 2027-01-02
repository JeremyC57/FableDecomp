// Behaviour test of 0x00452045, CPersistContext::Transfer<ETutorialCategory>(ETutorialCategory&), run on the row's own object.
// Expected from the code of Fable.exe: the check with an empty key, then mode 3 writes the value, mode 2 has it read out of the stream by the traits' reader, the modes 0, 1, 4 and 5 leave it alone.
// No other byte changes. The reader 0x0040FEF0 is outside this object; the stand-in also looks at the traits object it gets: its default value is 0.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
struct Member { int Offset; };
static const Member g_members[1] = { { 0x30 } };
static char g_def[0x3c], g_contextBlock[0x34], g_log[1024], g_want[1024]; static int g_out;
static char* const g_context = g_contextBlock + 4;   // the register that VC7.1 pushes for the local is the context: its bits are not all 0
static D Bits(const void* p) { D v; memcpy(&v, p, 4); return v; }
static void Say(const char* kind, D bits) { sprintf(g_log + strlen(g_log), "%s%lX ", kind, bits); }
static void Want(const char* kind, D bits) { sprintf(g_want + strlen(g_want), "%s%lX ", kind, bits); }
static D Place(void* p) { return (D)((char*)p - g_def); }
// the stream: position +4, current pointer +0xC, size +0x10, bytes left of the chunk +0x14
static char g_bytes[256], g_stream[0x1C]; static int g_chunk, g_refills;
static void Take(char* to, int n) { long& position = At<long>(g_stream, 4); memcpy(to, g_bytes + position, n); position += n; At<char*>(g_stream, 0xC) = g_bytes + position; long& left = At<long>(g_stream, 0x14); left -= n; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Reader(long* traits, D, char* s, char* value) { CHECK(*traits == 0 && s == g_stream); ++g_refills; Say("R", Place(value)); Take(value, 4); }
extern "C" void __fastcall Check(void* c, D, const char* name) { CHECK(c == g_context && name[0] == 0); Say("K", 0); }
extern "C" void __fastcall WriteLong(void* out, D, long v) { CHECK(out == &g_out); Say("L", (D)v); }
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Check@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z=@Reader@16")
extern "C" void __fastcall Function(char* context, D, void* value);
#pragma comment(linker, "/alternatename:@Function@12=??$Transfer@W4ETutorialCategory@@@CPersistContext@@QAEXAAW4ETutorialCategory@@@Z")
static void Run(void (__fastcall* function)(char*, D, void*), char* object, void* argument)
{
    char* level = (char*)_alloca(16); function(object, 0, argument); CHECK(level - (char*)_alloca(16) == 16);   // the function takes its argument off the stack
}
static char g_result[sizeof g_def]; static int g_taken;
static void Start(int mode, int chunk)
{
    int i; for (i = 0; i < (int)sizeof g_def; ++i) g_def[i] = (char)Random(256); for (i = 0; i < 256; ++i) g_bytes[i] = (char)(Random(3) ? Random(256) : 0);
    memset(g_contextBlock, 0x5B, sizeof g_contextBlock); At<long>(g_context, 0x18) = mode; At<void*>(g_context, 0x24) = mode == 2 ? g_stream : 0; At<void*>(g_context, 0x28) = mode == 3 ? &g_out : 0;
    memset(g_stream, 0, sizeof g_stream); g_chunk = chunk; At<char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x10) = sizeof g_bytes; At<long>(g_stream, 0x14) = chunk; g_log[0] = g_want[0] = 0; g_taken = g_refills = 0;
    memcpy(g_result, g_def, sizeof g_def);
}
// what one member has to do: the calls and the new value
static void Expect(const Member& m, int mode)
{
    char* now = g_result + m.Offset; Want("K", 0);
    if (mode == 3) Want("L", Bits(now));
    if (mode == 2) { Want("R", m.Offset); memcpy(now, g_bytes, 4); g_taken = 4; }
}
static void Compare() { CHECK(!strcmp(g_log, g_want)); CHECK(!memcmp(g_def, g_result, sizeof g_def)); CHECK(At<long>(g_stream, 4) == g_taken); }
int main()
{
    int refills = 0;
    for (int round = 0; round < 40; ++round) for (int mode = 0; mode < 6; ++mode) for (int chunk = 0; chunk < 60; chunk += chunk < 9 ? 1 : 17) {
        Start(mode, chunk); Expect(g_members[0], mode); Run(Function, g_context, g_def + g_members[0].Offset); Compare(); refills += g_refills;
    }
    CHECK(refills > 0); printf(g_fails ? "FAIL\n" : "CEngineLightingManager_00452045_TEST PASS\n"); return g_fails ? 1 : 0;
}
