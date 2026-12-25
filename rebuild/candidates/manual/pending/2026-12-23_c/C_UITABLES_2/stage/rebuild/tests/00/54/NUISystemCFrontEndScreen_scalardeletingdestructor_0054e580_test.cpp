// Behaviour model of NUISystem::CFrontEndScreen::`scalar deleting destructor' (row 0x0054E580, ??_G): delete through a base pointer runs the destructor chain once and
// frees the object; an explicit virtual destructor call (flags 0) runs it without freeing. A model of the same class shape with one base per class table;
// the row's object is that of the constructor's unit, whose own function and copies are compared with Fable.exe.
#include <cstdio>
#include <cstdlib>
static int g_order[8], g_n = 0, g_frees = 0; static void* g_freed = 0;
void* operator new(unsigned int n) { return std::malloc(n ? n : 1); }
void operator delete(void* p) { ++g_frees; g_freed = p; std::free(p); }
class Interface { public: virtual ~Interface() { g_order[g_n++] = 1; } };
class Observer { public: int events[4]; virtual ~Observer() { g_order[g_n++] = 2; } };
class Param { public: int type; virtual ~Param() { g_order[g_n++] = 3; } };
class Component : public Interface, public Observer, public Param { public: int state; virtual ~Component() { g_order[g_n++] = 4; } };
class CFrontEndScreen : public Component { public: int own[2]; virtual ~CFrontEndScreen() { g_order[g_n++] = 5; } };
static bool chain() { return g_n == 5 && g_order[0] == 5 && g_order[1] == 4 && g_order[2] == 3 && g_order[3] == 2 && g_order[4] == 1; }
int main()
{
    CFrontEndScreen* p = new CFrontEndScreen;
    Interface* first = p;
    delete first;
    if (!chain() || g_frees != 1 || g_freed != (void*)p) { std::printf("0054e580 FAIL delete through the first base\n"); return 1; }
    p = new CFrontEndScreen; g_n = 0; g_frees = 0;
    Param* third = p;                          // the third table's entry moves the pointer back to the whole object
    delete third;
    if (!chain() || g_frees != 1 || g_freed != (void*)p) { std::printf("0054e580 FAIL delete through the third base\n"); return 1; }
    p = new CFrontEndScreen; g_n = 0; g_frees = 0;
    p->~CFrontEndScreen();
    if (!chain() || g_frees != 0) { std::printf("0054e580 FAIL without freeing\n"); return 1; }
    std::free(p);
    std::printf("CLandscapeBackgroundPatch_0054e580_TEST PASS\n");
    return 0;
}
