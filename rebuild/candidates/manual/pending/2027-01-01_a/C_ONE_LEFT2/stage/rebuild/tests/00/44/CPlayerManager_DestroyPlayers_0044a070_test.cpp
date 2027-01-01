// Behaviour test for 0x0044A070 CPlayerManager::DestroyPlayers: links the row's object. Player 0..n-1 is ended, each found by its number (the neutral player for a missing one); then every player is deleted, an empty place is passed over; the list is empty and both numbers are set back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?Uninitialise@CPlayer@@QAEXXZ=@End@4")
#pragma comment(linker, "/alternatename:?g_NoPlayerNumber_013760b0@@3JA=_g_none")
#pragma comment(linker, "/alternatename:@Row@4=?DestroyPlayers@CPlayerManager@@AAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Player { void* const* table; char pad[0x24]; long number; }; struct Manager { void* table; void* component; void* definitions; Player **start, **finish, **room; long neutral, main; }; static Manager g_manager; static Player g_players[4]; static Player* g_list[5];
extern "C" long g_none = -5; static int g_log[16], g_steps, g_hole;
extern "C" void __fastcall End(Player* self) { g_log[g_steps++] = (int)(self - g_players); if (g_hole >= 0 && g_steps == g_manager.finish - g_manager.start) g_list[g_hole] = 0; }
static void* __fastcall Delete(Player* self, int, unsigned int flag) { WANT(flag == 1); g_log[g_steps++] = 16 + (int)(self - g_players); return self; }
extern "C" void __fastcall Row(Manager* self);
int main()
{
    static void* table[4] = { (void*)Delete, (void*)Never, (void*)Never, (void*)Never };
    for (int count = 0; count <= 4; ++count) for (int k = 0; k < 256; ++k) for (int neutral = 0; neutral < (count ? count : 1); ++neutral) for (g_hole = -1; g_hole < count; ++g_hole) {
        int i, j, n = 0, want[16]; for (i = 0; i < 4; ++i) { g_players[i].table = table; g_players[i].number = k >> 2 * i & 3; g_list[i] = g_players + i; } g_manager.start = g_list; g_manager.finish = g_list + count; g_manager.room = g_list + 5; g_manager.neutral = neutral; g_manager.main = 9;
        for (i = 0; i < count; ++i) { want[n] = neutral; for (j = count; j-- > 0;) if (g_players[j].number == i) want[n] = j; ++n; } for (i = 0; i < count; ++i) if (i != g_hole) want[n++] = 16 + i;
        g_steps = 0; Row(&g_manager); WANT(g_steps == n && memcmp(g_log, want, n * sizeof(int)) == 0 && g_manager.start == g_list && g_manager.finish == g_list && g_manager.room == g_list + 5 && g_manager.neutral == -5 && g_manager.main == -5); if (g_bad) return 1;
    }
    printf(g_bad ? "0044a070_TEST FAIL\n" : "0044a070_TEST PASS\n");
    return g_bad ? 1 : 0;
}
