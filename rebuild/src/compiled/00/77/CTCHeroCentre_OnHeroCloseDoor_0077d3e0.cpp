// Leaf: ?OnHeroCloseDoor@CTCHeroCentre@@QAEXXZ
class CPlayerGui {
public:
    void Open();   // 0x004374B0
};
struct CSingletonTarget;
extern CSingletonTarget* g_singleton_13b8790;

class CTCHeroCentre { public: void OnHeroCloseDoor(); public:
    char pad[0x10];
    int CurrentGUIMode;
};

void CTCHeroCentre::OnHeroCloseDoor()
{
    switch (this->CurrentGUIMode) {
    case 1:
        this->CurrentGUIMode = 0;
        ((CPlayerGui*)(g_singleton_13b8790))->Open();
        break;
    }
}