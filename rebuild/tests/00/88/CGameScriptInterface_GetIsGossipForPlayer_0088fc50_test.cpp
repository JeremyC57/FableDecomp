// GetIsGossipForPlayer returns the static map CTCAIScratchpad::IsGossipForPlayer, not the other gossip map, whatever object it is called on.
#include "../src/compiled/00/88/CGameScriptInterface_GetIsGossipForPlayer_0088fc50.cpp"
#include <cstdio>
#include <cstdlib>
extern "C" void* __cdecl malloc(unsigned int);
CCharString::~CCharString() { }
std::map<CCharString, bool> CTCAIScratchpad::ActiveGossipCategories;
std::map<CCharString, bool> CTCAIScratchpad::IsGossipForPlayer;
int main()
{
    static double first[16], second[16];
    CGameScriptInterface* a = reinterpret_cast<CGameScriptInterface*>(first);
    CGameScriptInterface* b = reinterpret_cast<CGameScriptInterface*>(second);
    const std::map<CCharString, bool>* found = &a->CGameScriptInterface::GetIsGossipForPlayer();
    if (found != &CTCAIScratchpad::IsGossipForPlayer || found == &CTCAIScratchpad::ActiveGossipCategories) { std::printf("FAIL: another map\n"); return 1; }
    if (&b->CGameScriptInterface::GetIsGossipForPlayer() != found) { std::printf("FAIL: depends on the object\n"); return 1; }
    std::printf("AUTO_TINY_0088fc50_TEST PASS\n");
    return 0;
}
