// Behaviour test for 0x00C377E0: CSoundResource::GetEventManager()
// The way through registry, atmosphere system and sound system.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ")
int main()
{
    static char sound[0x14], registry[0xD4], atmosphere[0xA4], system[0x84]; static int manager; At<void*>(sound, 0) = registry; At<void*>(registry, 0) = atmosphere; At<void*>(atmosphere, 4) = system; At<void*>(system, 0x38) = &manager; CHECK(Function(sound) == &manager);
    printf(g_fails ? "00c377e0_TEST FAIL\n" : "00c377e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
