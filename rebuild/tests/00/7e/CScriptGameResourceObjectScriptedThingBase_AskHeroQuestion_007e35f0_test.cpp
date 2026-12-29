// Behaviour test for 0x007E35F0 CTCAtmosPlayer::SetPos(const C3DVector&), linked with the row's object (the test only declares the function): the position goes on
// to the sound emitter (+0xc), by its virtual function at +0x3c; without an emitter nothing happens.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
class C3DVector { public: float X, Y, Z; };
class CTCAtmosPlayer { public: long Word[5]; void SetPos(const C3DVector& position); };
static int g_calls, g_others; static void* g_self; static const void* g_at;
static void __fastcall SetPos(void* self, int, const void* at) { ++g_calls; g_self = self; g_at = at; }
static void __fastcall Other(void*, int, const void*) { ++g_others; }
int main()
{
    void* vtable[24]; for (int i = 0; i < 24; ++i) vtable[i] = (void*)Other; vtable[0x3c / 4] = (void*)SetPos;
    void** emitter = vtable; C3DVector at = { 1, 2, 3 }; CTCAtmosPlayer player, before; memset(&player, 0x5A, sizeof(player)); player.Word[3] = (long)&emitter; before = player;
    player.SetPos(at); CHECK(g_calls == 1 && g_others == 0 && g_self == &emitter && g_at == &at && memcmp(&player, &before, sizeof(player)) == 0);
    player.Word[3] = 0; before = player; player.SetPos(at); CHECK(g_calls == 1 && g_others == 0 && memcmp(&player, &before, sizeof(player)) == 0);
    printf("RB_7e35f0_OK\n");
    return 0;
}
