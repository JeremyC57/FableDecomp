// Behaviour test for 0x00C4C2F0: PKRACMasterObject::PKRACMasterObject(IUserCallback* callback, unsigned long context)
// It links the row's own object. Expected from the code of Fable.exe: the three counters are 0, callback and context are kept, the object is not finalised; the section is built by its own constructor; nothing else is written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// the master object: +0 sent, +4 come back, +8 failures, +C callback, +10 section (18h bytes), +28 finalised, +2C context
static char g_master[0x30]; static bool g_locked;
static void Set(unsigned sent, unsigned back, unsigned failures, bool finalised) { memset(g_master, 0xAB, sizeof g_master); At<unsigned>(g_master, 0) = sent; At<unsigned>(g_master, 4) = back; At<unsigned>(g_master, 8) = failures; At<bool>(g_master, 0x28) = finalised; }
static bool Is(unsigned sent, unsigned back, unsigned failures, bool finalised) { for (int i = 0x10; i < 0x30; ++i) if (i != 0x28 && g_master[i] != (char)0xAB) return false; return At<unsigned>(g_master, 0) == sent && At<unsigned>(g_master, 4) == back && At<unsigned>(g_master, 8) == failures && At<bool>(g_master, 0x28) == finalised; }
extern "C" void* __fastcall Function(void* object, void*, void* callback, unsigned long context);
#pragma comment(linker, "/alternatename:@Function@16=??0PKRACMasterObject@@QAE@PAUIUserCallback@@K@Z")
static int g_sections; extern "C" void* __fastcall Section(void* p) { CHECK(p == g_master + 0x10); ++g_sections; return p; }
#pragma comment(linker, "/alternatename:??0PKCCriticalSection@@QAE@XZ=@Section@4")
int main()
{
    memset(g_master, 0xAB, sizeof g_master); int callback; CHECK(Function(g_master, 0, &callback, 0x12345678) == g_master);
    CHECK(g_sections == 1 && At<void*>(g_master, 0xC) == &callback && At<unsigned>(g_master, 0x2C) == 0x12345678);
    At<unsigned>(g_master, 0x2C) = 0xABABABAB; CHECK(Is(0, 0, 0, false));
    printf(g_fails ? "00c4c2f0_TEST FAIL\n" : "00c4c2f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
