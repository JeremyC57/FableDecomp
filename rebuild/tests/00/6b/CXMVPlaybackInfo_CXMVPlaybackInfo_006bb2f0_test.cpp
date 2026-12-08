// Pass: 006bb2f0_TEST PASS
// Behaviour test for 0x006BB2F0 CGameTimeManager::SetAsUsingVillageTime(bool): calls the row (thiscall, ret 4); the byte at +0x18
// (UsingVillageTime) is cleared whatever the argument, and no other byte of the object changes.
#include <cstdio>
#include <cstring>

class CGameTimeManager {
public:
    void SetAsUsingVillageTime(bool value);   // ?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z (the row)
};

static bool check(bool arg)
{
    unsigned char buf[64];
    std::memset(buf, 0xAB, sizeof(buf));
    buf[0x18] = 1;
    reinterpret_cast<CGameTimeManager*>(buf)->SetAsUsingVillageTime(arg);
    if (buf[0x18] != 0) return false;
    for (int i = 0; i < 64; ++i)
        if (i != 0x18 && buf[i] != 0xAB) return false;
    return true;
}

int main()
{
    if (!check(true) || !check(false)) { std::printf("006bb2f0_TEST FAIL\n"); return 1; }
    std::printf("OK_006bb2f0\n");
    return 0;
}
