// Leaf: ?OnHeroCloseDoor@CTCHeroCentre@@QAEXXZ
class CPlayerGui {
public:
    void Open();   // 0x004374B0
};
#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // 0x013B8790 = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (Ego_r.pdb, FableWin.pdb)

class CTCHeroCentre { public: void OnHeroCloseDoor(); public:
    char pad[0x10];
    int CurrentGUIMode;
};

void CTCHeroCentre::OnHeroCloseDoor()
{
    switch (this->CurrentGUIMode) {
    case 1:
        this->CurrentGUIMode = 0;
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Open();
        break;
    }
}