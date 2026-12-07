#include <cstdio>
struct Data { int id; };
struct Game { int id; };
struct Base { virtual ~Base() {} char body[0x3c]; };
struct Script : Base { Game* game; Script(Game& g) : game(&g) {} };
static Base* Alloc(Data*, Game& g) { return new Script(g); }
int main()
{
    Data d = { 1 }; Game g = { 2 };
    Base* b = Alloc(&d, g);
    if (!b || static_cast<Script*>(b)->game != &g || sizeof(Script) != 0x44) { std::printf("00ee90a0_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00ee90a0_TEST PASS\n");
    return 0;
}