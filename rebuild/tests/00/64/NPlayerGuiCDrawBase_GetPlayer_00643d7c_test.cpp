#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayer.h"
#include <stdio.h>
#include <stdlib.h>

static CPlayerManager managers[4];
static CPlayer players[8];
static unsigned int manager_index, player_index, calls;
static unsigned long unused_world, unused_component, unused_bank;

NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& gui, std::vector<CDrawBase*>&)
    : PlayerGui(gui), PlayerManager(managers[manager_index]),
      World(*reinterpret_cast<CWorld*>(&unused_world)),
      Component(*reinterpret_cast<CMainGameComponent*>(&unused_component)),
      Bank(*reinterpret_cast<CGraphicDataBank*>(&unused_bank)), Drawing(false) {}
NPlayerGui::CDrawBase::~CDrawBase() {}
void NPlayerGui::CDrawBase::ClearPrimitives() { abort(); }
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { abort(); }
CPlayer& CPlayerManager::GetMainPlayer()
{
    if (this != &managers[manager_index]) abort();
    ++calls;
    return players[player_index];
}
int main()
{
    CPlayerGui gui;
    std::vector<NPlayerGui::CDrawBase*> drawers;
    unsigned int cases = 0;
    for (manager_index = 0; manager_index < 4; ++manager_index) {
        NPlayerGui::CDrawBase panel(gui, drawers);
        for (unsigned int round=0; round<32; ++round) {
            for (player_index = 0; player_index < 8; ++player_index) {
                if (&panel.GetPlayer() != &players[player_index] || calls != ++cases) return 1;
            }
        }
    }
    printf("00643d7c_TEST PASS (%u cases)\n", cases);
    return 0;
}
