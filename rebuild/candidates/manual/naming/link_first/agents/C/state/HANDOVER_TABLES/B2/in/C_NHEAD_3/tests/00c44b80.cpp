// Behaviour test for 0x00C44B80: CAmbientEmitter::ReleaseSounds()
// Lists of 0 to 3 sounds: each first one leaves the list, then goes back to the registry.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ReleaseSounds@CAmbientEmitter@@QAEXXZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_emitter[0x8c], g_zone[0x168], g_cursor[0x50], g_registry[0xD4], g_sounds[3][0x14]; static int g_next;
static void SetUp() { At<void*>(g_emitter, 0) = g_zone; At<void*>(g_zone, 0) = g_cursor; At<void*>(g_cursor, 0) = g_registry; g_next = 0; }
static int g_count;
extern "C" void* __fastcall First(void* self) { CHECK(self == g_emitter + 0x50); return g_next < g_count ? g_sounds[g_next] : 0; }
extern "C" void __fastcall Remove(void* self, void*, void* sound) { CHECK(self == g_emitter + 0x50 && sound == g_sounds[g_next]); ++g_next; Log("remove"); }
extern "C" void __fastcall Release(void* self, void*, void* sound) { CHECK(self == g_registry && sound == g_sounds[g_next - 1]); Log("release"); }
#pragma comment(linker, "/alternatename:?ReleaseSound@CResourceRegistry@@QAEXPAUCSoundResource@@@Z=@Release@12")
int main()
{
    TableWith(11, (void*)First); At<void*>(g_emitter, 0x50) = TableWith(8, (void*)Remove); static const char* const want[4] = { "", "remove release ", "remove release remove release ", "remove release remove release remove release " };
    for (g_count = 0; g_count < 4; ++g_count) { SetUp(); Function(g_emitter); EXPECT(want[g_count]); CHECK(g_next == g_count); }
    printf(g_fails ? "00c44b80_TEST FAIL\n" : "00c44b80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
