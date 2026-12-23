// SetReverbParameters does nothing in the release build: neither the resources nor the parameters change.
#include "../src/compiled/00/c1/E2_E2_00c1c210.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c1c210_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    static unsigned char room[0x1c], block[84]; int i;
    for (i = 0; i < 0x1c; ++i) room[i] = static_cast<unsigned char>(i + 1);
    for (i = 0; i < 84; ++i) block[i] = static_cast<unsigned char>(200 - i);
    reinterpret_cast<CAudioResources*>(room)->SetReverbParameters(*reinterpret_cast<const LHA::CReverbParameters*>(block));
    for (i = 0; i < 0x1c; ++i) CHECK(room[i] == i + 1);
    for (i = 0; i < 84; ++i) CHECK(block[i] == 200 - i);
    std::printf("OK_00c1c210\n");
    return 0;
}
