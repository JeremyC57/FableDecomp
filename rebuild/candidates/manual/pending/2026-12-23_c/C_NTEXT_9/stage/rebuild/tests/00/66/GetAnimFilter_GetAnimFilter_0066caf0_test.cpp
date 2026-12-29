// Links the row object: CRegionMinimap::GetRegionMinimapTexture gives the member at +0x34.
#include <stdio.h>
#include <string.h>
class CTexture;
class CRegionMinimap { public: CTexture* GetRegionMinimapTexture(); };
#define CHECK(x) if (!(x)) { printf("0066caf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long map[32];
    CHECK((void*)((CRegionMinimap*)map)->GetRegionMinimapTexture() == &map[13])
    printf("OK_0066caf0\n");
    return 0;
}
