// Behaviour test for 0055a7c0 NUISystem::CDraggable::UpdateMouseCursor (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Item { int type; bool dragged; }; static int cursor = 0; /* 1 hand, 2 closed hand, 3 pointer */
static Item* hovered[4]; static int nhovered = 0;
static bool IsDraggable(const Item* i) { return i->type == 35 || i->type == 41; }
static bool observing = true;
static void f(bool was_dragged) { if (!observing) return; bool any = false, dragged = was_dragged; for (int k = 0; k < nhovered; ++k) if (IsDraggable(hovered[k])) { any = true; if (dragged || hovered[k]->dragged) dragged = true; } cursor = !any ? 3 : dragged ? 2 : 1; }
int main(void)
{
    Item a = { 35, false }, b = { 41, true }, c = { 7, true }; nhovered = 0; f(true); OK(cursor == 3); hovered[0] = &c; nhovered = 1; f(false); OK(cursor == 3);
    hovered[1] = &a; nhovered = 2; f(false); OK(cursor == 1); f(true); OK(cursor == 2); hovered[2] = &b; nhovered = 3; f(false); OK(cursor == 2);
    observing = false; cursor = 0; f(false); OK(cursor == 0);
    if (bad) { printf("0055a7c0_TEST FAIL\n"); return 1; }
    printf("0055a7c0_TEST PASS\n");
    return 0;
}
