#include <stdio.h>
#include <string.h>

class CEngineLandscapeMap {
    friend int main();
private:
    virtual void RelocateData(long relocationType, void* oldBase, void* newBase, long byteDelta);   // 0x00BDC130
};

int main()
{
    unsigned long map[64], before[64];
    memset(map, 0x5a, sizeof(map));
    memcpy(before, map, sizeof(map));
    ((CEngineLandscapeMap*)map)->CEngineLandscapeMap::RelocateData(7, (void*)0x1000, (void*)0x2000, 0x1000);
    if (memcmp(map, before, sizeof(map))) return 1;                                        // it changes nothing
    printf("LANDSCAPE_MAP_RELOCATE_DATA_TEST PASS\n");
    return 0;
}
