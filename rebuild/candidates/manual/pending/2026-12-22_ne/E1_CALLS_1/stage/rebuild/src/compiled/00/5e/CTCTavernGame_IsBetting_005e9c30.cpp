// Leaf: ?IsBetting@CTCTavernGame@@QAE_NXZ
class CTCTavernGame { public: bool IsBetting(); public:
    char pad[0xa8];
    int stateA;
    char pad2[0xc0 - 0xa8 - 4];
    int stateB;
};

bool CTCTavernGame::IsBetting() {
    return this->stateB == 0x2d && this->stateA == 0x5;
}