#include <cstdio>
// Behaviour of CTCHeroSpecialMovement::SetSprinting (0x007E0670): starting asks the thing only when not already
// sprinting and needs its approval; stopping always clears.
class CThing { public: bool canSprint; int asked; };
namespace NCreatureMode { bool IsAvailableForHeroSprint(CThing const& thing) { ++const_cast<CThing&>(thing).asked; return thing.canSprint; } }
class CTCHeroSpecialMovement { public:
    CThing* ParentThing;
    bool Sprinting;
    void SetSprinting(bool sprinting)
    {
        if (sprinting) {
            if (!Sprinting && NCreatureMode::IsAvailableForHeroSprint(*ParentThing))
                Sprinting = true;
        } else if (Sprinting)
            Sprinting = false;
    }
};
int main()
{
    CThing thing; thing.canSprint = false; thing.asked = 0;
    CTCHeroSpecialMovement m; m.ParentThing = &thing; m.Sprinting = false;
    m.SetSprinting(true);
    if (m.Sprinting || thing.asked != 1) { std::printf("007e0670_TEST FAIL\n"); return 1; }
    thing.canSprint = true;
    m.SetSprinting(true);
    if (!m.Sprinting || thing.asked != 2) { std::printf("007e0670_TEST FAIL\n"); return 1; }
    m.SetSprinting(true);   // already sprinting: no query
    if (!m.Sprinting || thing.asked != 2) { std::printf("007e0670_TEST FAIL\n"); return 1; }
    m.SetSprinting(false);
    if (m.Sprinting || thing.asked != 2) { std::printf("007e0670_TEST FAIL\n"); return 1; }
    std::printf("007e0670_TEST PASS\n");
    return 0;
}
