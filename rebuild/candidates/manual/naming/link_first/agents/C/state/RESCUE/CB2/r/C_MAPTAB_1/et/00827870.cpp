#include <cstdio>
#include <cstdlib>

class CMap {
public:
    virtual float DrawGetSeaLevel(float scale) const;
    char pad[0x1d08 - 4];
    float seaLevel;                       // +0x1d08
};

int main()
{
    CMap* m = (CMap*)std::calloc(1, sizeof(CMap));
    m->seaLevel = 42.5f;
    float r = m->CMap::DrawGetSeaLevel(0.0f);
    std::free(m);
    if (r == 42.5f)
        printf("00827870_TEST PASS\n");
    else
        printf("FAIL %f\n", r);
    return 0;
}
