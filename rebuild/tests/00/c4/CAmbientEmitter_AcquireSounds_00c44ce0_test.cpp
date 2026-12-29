// Behaviour test for 0x00C44CE0: CAmbientEmitter::AcquireSounds()
// Definitions with 0 to 3 sound numbers: each is acquired from the registry and put into the list, in order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?AcquireSounds@CAmbientEmitter@@QAEXXZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_emitter[0x8c], g_zone[0x168], g_cursor[0x50], g_registry[0xD4], g_sounds[3][0x14]; static int g_next;
static void SetUp() { At<void*>(g_emitter, 0) = g_zone; At<void*>(g_zone, 0) = g_cursor; At<void*>(g_cursor, 0) = g_registry; g_next = 0; }
static char g_definition[0xc], g_set[0x14]; static unsigned long g_numbers[3] = { 0x11, 0x80000022, 0x33 };
extern "C" void* __fastcall Acquire(void* self, void*, unsigned int number) { CHECK(self == g_registry && number == g_numbers[g_next]); Log("acquire"); return g_sounds[g_next]; }
extern "C" void __fastcall Add(void* self, void*, void* sound) { CHECK(self == g_emitter + 0x50 && sound == g_sounds[g_next]); ++g_next; Log("add"); }
#pragma comment(linker, "/alternatename:?AcquireSound@CResourceRegistry@@QAEPAUCSoundResource@@I@Z=@Acquire@12")
int main()
{
    At<void*>(g_emitter, 0x50) = TableWith(9, (void*)Add); At<void*>(g_emitter, 4) = g_definition; At<void*>(g_definition, 8) = g_set; At<void*>(g_set, 8) = g_numbers; At<long>(g_set, 0xc) = 9; static const char* const want[4] = { "", "acquire add ", "acquire add acquire add ", "acquire add acquire add acquire add " };
    for (int count = 0; count < 4; ++count) { SetUp(); At<long>(g_set, 0x10) = count; Function(g_emitter); EXPECT(want[count]); }
    printf(g_fails ? "00c44ce0_TEST FAIL\n" : "00c44ce0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
