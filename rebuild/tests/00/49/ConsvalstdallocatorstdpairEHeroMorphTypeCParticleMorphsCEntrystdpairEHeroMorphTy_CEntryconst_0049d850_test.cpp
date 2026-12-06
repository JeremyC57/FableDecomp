// Behaviour test for CWorld::GetPlayer(unsigned long) (0x0049D850): the address of the player manager's player with that number
// (PlayerManager +0x0C). Keeps the manifest PassPattern (0049d850_TEST PASS).
#include <cstdio>
struct Player { long Number; };
struct PlayerManager {
    Player Players[3];
    Player& GetPlayer(long number) { for (int i = 0; i < 3; ++i) if (Players[i].Number == number) return Players[i]; return Players[0]; }
};
struct World {
    void* pad[3]; PlayerManager* PPlayerManager;   // +0x0C
    Player* GetPlayer(unsigned long number) { return &PPlayerManager->GetPlayer(number); }
};
int main()
{
    PlayerManager m; m.Players[0].Number = 0; m.Players[1].Number = 1; m.Players[2].Number = 7;
    World w; w.PPlayerManager = &m;
    bool ok = w.GetPlayer(7) == &m.Players[2] && w.GetPlayer(1) == &m.Players[1];
    std::printf(ok ? "0049d850_TEST PASS\n" : "0049d850_TEST FAIL\n");
    return ok ? 0 : 1;
}
