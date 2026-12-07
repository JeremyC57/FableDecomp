#include <cstdio>
struct Data { int id; };
struct Game { int id; };
struct Base { virtual ~Base() {} };
static Data* g_data = 0; static Game* g_game = 0;
struct Script : Base { Script(Data* d, Game& g) { g_data = d; g_game = &g; } char pad[0x90]; };
static Base* Alloc(Data* d, Game& g) { return new Script(d, g); }
int main()
{
    Data d = { 1 }; Game g = { 2 };
    Base* b = Alloc(&d, g); if (!b || g_data != &d || g_game != &g || sizeof(Script) != 0x94) { std::printf("00e62730_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00e62730_TEST PASS\n");
    return 0;
}