#include <cstdio>

class CPlayerGui {
public:
    void Open();
    int called;
};
// The row reads the player GUI through CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (0x013B8790): the test owns that static.
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
static CPlayerGui* MakeGui() { CPlayerGui* gui = new CPlayerGui; gui->called = 0; return gui; }
static CPlayerGui& g_target = *MakeGui();
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass(&g_target);
void CPlayerGui::Open()
{
    called++;
}

class CTCHeroCentre { public: void OnHeroCloseDoor(); public:
    char pad[0x10];
    int CurrentGUIMode;
};


int main() {
    CTCHeroCentre h;
    for (int i = 0; i < 0x10; ++i) h.pad[i] = 0;

    // Case 1: f10 == 1 -> reset to 0, call singleton
    h.CurrentGUIMode = 1;
    g_target.called = 0;
    h.OnHeroCloseDoor();
    if (h.CurrentGUIMode != 0) { printf("FAIL f10 case1\n"); return 1; }
    if (g_target.called != 1) { printf("FAIL call case1\n"); return 1; }

    // Case 2: f10 == 2 -> no change, no call
    h.CurrentGUIMode = 2;
    g_target.called = 0;
    h.OnHeroCloseDoor();
    if (h.CurrentGUIMode != 2) { printf("FAIL f10 case2\n"); return 1; }
    if (g_target.called != 0) { printf("FAIL call case2\n"); return 1; }

    // Case 3: f10 == 0 -> no change, no call
    h.CurrentGUIMode = 0;
    g_target.called = 0;
    h.OnHeroCloseDoor();
    if (h.CurrentGUIMode != 0) { printf("FAIL f10 case3\n"); return 1; }
    if (g_target.called != 0) { printf("FAIL call case3\n"); return 1; }

    printf("0077d3e0_TEST PASS\n");
    return 0;
}