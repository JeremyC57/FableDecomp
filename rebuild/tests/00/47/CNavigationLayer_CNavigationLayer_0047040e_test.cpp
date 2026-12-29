// Behaviour test for 0x0047040E CSoundMap::CSoundMap(), linked with the row's object: the three pointers of both vector maps and their Dirty bytes are
// cleared, the Compare bytes stay as they are.
#include <cstdio>
#include <cstring>
#include <new>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CSoundMap { public: CSoundMap(); unsigned long Words[8]; };
int main()
{
    unsigned char block[0x28];
    std::memset(block, 0xAB, sizeof(block));
    CSoundMap* map = new (block) CSoundMap;
    CHECK((void*)map == (void*)block);
    for (int i = 0; i < 0x28; ++i) {
        int at = i & 15;
        bool cleared = i < 0x20 && (at < 12 || at == 13);
        CHECK(block[i] == (cleared ? 0 : 0xAB));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("OK_0x0047040e\n");
    return 0;
}
