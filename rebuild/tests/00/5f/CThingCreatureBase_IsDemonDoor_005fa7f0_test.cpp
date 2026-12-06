#include <cstdio>
struct Creature { unsigned char flags; bool IsDemonDoor() const { return ((flags >> 3) & 1) != 0; } };
static bool run(unsigned char f) { Creature c = { f }; bool (Creature::*p)() const = &Creature::IsDemonDoor; return (c.*p)(); }
int main()
{
    if (!(run(0x08) && !run(0xF7) && run(0xFF))) { std::printf("005fa7f0_TEST FAIL\n"); return 1; }
    std::printf("005fa7f0_TEST PASS\n");
    return 0;
}