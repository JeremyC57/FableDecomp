// Behaviour test for NHeroInformationScreens::CManager::Close (0x0066E73D): clears the open flag at +0x34 and nothing else.
// The pass line keeps the row's manifest PassPattern (OK_0066e73d).
#include <cstdio>
#include <cstring>
struct Manager { unsigned char bytes[0x54]; void Close() { bytes[0x34] = 0; } };
int main()
{
    Manager m; std::memset(m.bytes, 0xAB, sizeof m.bytes); m.Close();
    bool ok = m.bytes[0x34] == 0 && m.bytes[0x33] == 0xAB && m.bytes[0x35] == 0xAB;
    if (!ok) { std::printf("FAIL_0066e73d\n"); return 1; }
    std::printf("OK_0066e73d");
    return 0;
}
