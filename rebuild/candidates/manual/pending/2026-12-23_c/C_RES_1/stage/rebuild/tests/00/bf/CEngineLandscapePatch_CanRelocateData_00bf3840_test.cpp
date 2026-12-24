#include <stdio.h>
#include <string.h>

class CEngineLandscapePatch {
    friend int main();
private:
    virtual bool CanRelocateData(long relocationType) const;                               // 0x00BF3840
};

int main()
{
    unsigned char map[0x60];
    unsigned long patch[16];
    memset(map, 0, sizeof(map));
    memset(patch, 0, sizeof(patch));
    patch[1] = (unsigned long)map;                                                          // +0x04 the patch's map
    const CEngineLandscapePatch* p = (const CEngineLandscapePatch*)patch;
    if (!p->CEngineLandscapePatch::CanRelocateData(0)) return 1;
    map[0x5c] = 1;                                                                         // +0x5c the map's memory freeing is locked
    if (p->CEngineLandscapePatch::CanRelocateData(0)) return 2;
    printf("LANDSCAPE_PATCH_CAN_RELOCATE_TEST PASS\n");
    return 0;
}
