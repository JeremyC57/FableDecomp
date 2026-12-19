#include <cstdio>
// Behaviour of CThing::IsLevelLess (0x004C7930): false with no base def; otherwise the def's LevelLess bit (bit 3 of +0x41).
class CThingBaseDef { public: char pad[0x41]; unsigned char flags; bool LevelLess() const { return (flags & 0x8) != 0; } };
class CThing { public:
    const CThingBaseDef* PBaseDef;
    bool IsLevelLess() const
    {
        bool level_less = false;
        if (PBaseDef != 0 && PBaseDef->LevelLess())
            level_less = true;
        return level_less;
    }
};
int main()
{
    CThing t; CThingBaseDef d;
    for (int i = 0; i < (int)sizeof(d); ++i) ((char*)&d)[i] = 0;
    t.PBaseDef = 0;
    if (t.IsLevelLess()) { std::printf("FAIL null\n"); return 1; }
    t.PBaseDef = &d;
    d.flags = 0x00; if (t.IsLevelLess())  { std::printf("FAIL noflag\n"); return 1; }
    d.flags = 0x08; if (!t.IsLevelLess()) { std::printf("FAIL flag8\n"); return 1; }
    d.flags = 0xF7; if (t.IsLevelLess())  { std::printf("FAIL mask\n"); return 1; }
    d.flags = 0xFF; if (!t.IsLevelLess()) { std::printf("FAIL all\n"); return 1; }
    std::printf("CThing_004c7930_TEST PASS\n");
    return 0;
}
