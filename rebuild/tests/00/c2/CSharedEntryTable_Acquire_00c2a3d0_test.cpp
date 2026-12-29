// Behaviour test for 0x00C2A3D0: CResourceRegistry::AcquireSound(number)
// A sound that is there, a new one, and a constructor that throws: the reference count, the key that slot 17 of the list gets, the size of the block.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, unsigned int number);
#pragma comment(linker, "/alternatename:@Function@12=?AcquireSound@CResourceRegistry@@QAEPAUCSoundResource@@I@Z")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
extern "C" { static int s_u; }
static char g_registry[0xD4], g_sound[0x14];
static void* g_found; static unsigned long g_key; static int g_throw; static char g_block[0x14]; static int g_freed;
void* __cdecl operator new(unsigned int size) { CHECK(size == 0x14); Log("new"); memset(g_block, 0x5A, sizeof g_block); return g_throw == 2 ? 0 : g_block; }
void __cdecl operator delete(void* block) throw() { CHECK(block == g_block); ++g_freed; Log("free"); }
extern "C" void* __fastcall Find(void* self, void*, const unsigned long* key) { CHECK(self == g_registry + 0x38 && *key == g_key); Log("find"); return g_found; }
extern "C" void* __fastcall Construct(void* self, void*, void* registry, unsigned int number) { CHECK(self == g_block && registry == g_registry && number == g_key); Log("construct"); if (g_throw == 1) throw 5; At<long>(self, 0x10) = 7; return self; }
#pragma comment(linker, "/alternatename:??0CSoundResource@@QAE@PAVCResourceRegistry@@I@Z=@Construct@16")
int main()
{
    At<void*>(g_registry, 0x38) = TableWith(17, (void*)Find);
    g_key = 0x80001234; g_found = g_sound; At<long>(g_sound, 0x10) = 3; CHECK(Function(g_registry, 0, g_key) == g_sound && At<long>(g_sound, 0x10) == 4); EXPECT("find ");
    g_found = 0; g_key = 9; CHECK(Function(g_registry, 0, g_key) == g_block && At<long>(g_block, 0x10) == 8); EXPECT("find new construct ");
    g_throw = 1; int caught = 0; try { Function(g_registry, 0, g_key); } catch (int value) { caught = value; } CHECK(caught == 5 && g_freed == 1); EXPECT("find new construct free ");     // the unwind function gives the block back
    printf(g_fails ? "00c2a3d0_TEST FAIL\n" : "00c2a3d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
