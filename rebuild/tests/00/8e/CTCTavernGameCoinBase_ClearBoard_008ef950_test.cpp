// Links the row object: CTCTavernGameCoinBase::ClearBoard kills the living things of the owned coins and ends every coin.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); };
class CThing { public: void Kill(bool immediately); };
class CTCTavernGameCoinBase { public: void ClearBoard(); };
struct Coin { virtual void End(int flags) { if (flags) ++bad; order[ended++] = this; } unsigned char bytes[0x38]; static int ended, bad; static Coin* order[16]; };
int Coin::ended, Coin::bad; Coin* Coin::order[16];
static int g_kills, g_bad; static const void* g_killed[8];
CBaseObject* CBaseIntelligentPointer::GetPItem() const { CBaseObject* item; memcpy(&item, (const char*)this + 4, 4); return item; }      // the pointer lies at an odd address
void CBaseIntelligentPointer::SetPItem(CBaseObject*) { ++g_bad; }
void CThing::Kill(bool immediately) { if (!immediately) ++g_bad; if (g_kills < 8) g_killed[g_kills] = this; ++g_kills; }
static void Set(Coin& coin, bool owned, void* thing) { coin.bytes[0x20] = owned; memcpy(&coin.bytes[0x25], &thing, 4); }
#define CHECK(x) if (!(x)) { printf("008ef950_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Coin coins[6]; static unsigned char things[6][0x100]; unsigned long game[0x110 / 4]; memset(game, 0, sizeof game); int i;
    CHECK(sizeof(Coin) == 0x3c)
    for (i = 0; i < 6; ++i) { memset(things[i], 0, 0x100); things[i][0x91] = 0xFE; Set(coins[i], true, things[i]); }
    Set(coins[1], false, things[1]); things[2][0x91] = 1; Set(coins[3], true, 0);
    game[0xfc / 4] = (unsigned long)coins; game[0x100 / 4] = (unsigned long)(coins + 5); game[0x104 / 4] = (unsigned long)(coins + 6);
    ((CTCTavernGameCoinBase*)game)->ClearBoard();
    CHECK(g_kills == 2 && g_killed[0] == things[0] && g_killed[1] == things[4])
    CHECK(Coin::ended == 5 && Coin::bad == 0 && game[0xfc / 4] == (unsigned long)coins && game[0x100 / 4] == (unsigned long)coins && game[0x104 / 4] == (unsigned long)(coins + 6))
    for (i = 0; i < 5; ++i) CHECK(Coin::order[i] == coins + i)
    ((CTCTavernGameCoinBase*)game)->ClearBoard();
    CHECK(g_kills == 2 && Coin::ended == 5 && g_bad == 0)
    printf("008ef950_TEST PASS\n");
    return 0;
}
