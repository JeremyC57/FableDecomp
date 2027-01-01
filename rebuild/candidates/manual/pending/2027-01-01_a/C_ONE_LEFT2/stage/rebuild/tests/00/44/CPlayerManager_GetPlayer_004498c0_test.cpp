// Behaviour test for 0x004498C0 CPlayerManager::GetPlayer: links the row's object. The first player with the number; without one the neutral player.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?Uninitialise@CPlayer@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?g_NoPlayerNumber_013760b0@@3JA=_Never")
#pragma comment(linker, "/alternatename:@Row@12=?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Player { void* const* table; char pad[0x24]; long number; }; struct Manager { void* table; void* component; void* definitions; Player **start, **finish, **room; long neutral, main; }; static Manager g_manager; static Player g_players[4]; static Player* g_list[5];
extern "C" Player* __fastcall Row(Manager* self, int, long number);
int main()
{
    for (int count = 0; count <= 4; ++count) for (int k = 0; k < 256; ++k) for (int neutral = 0; neutral < 4; ++neutral) for (long number = -1; number < 5; ++number) {
        int i; for (i = 0; i < 4; ++i) { g_players[i].number = k >> 2 * i & 3; g_list[i] = g_players + i; } g_manager.start = g_list; g_manager.finish = g_list + count; g_manager.room = g_list + 5; g_manager.neutral = neutral; g_manager.main = 9;
        Player* want = g_list[neutral]; for (i = count; i-- > 0;) if (g_players[i].number == number) want = g_players + i; if (Row(&g_manager, 0, number) != want) { WANT(!"another player"); k = 256; break; }
    }
    printf(g_bad ? "004498c0_TEST FAIL\n" : "004498c0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
