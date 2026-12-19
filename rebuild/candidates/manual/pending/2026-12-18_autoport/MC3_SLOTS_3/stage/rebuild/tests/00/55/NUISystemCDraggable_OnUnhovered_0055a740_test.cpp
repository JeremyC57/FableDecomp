// Behaviour test for 0055a740 NUISystem::CDraggable::OnUnhovered (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Item { int type; bool dragged; }; static int cursor = 0; /* 1 hand, 2 closed hand, 3 pointer */
static Item* hovered[4]; static int nhovered = 0;
static bool IsDraggable(const Item* i) { return i->type == 35 || i->type == 41; }
static int base = 0; static bool have_cursor = true;
static void f(Item* self) { ++base; if (!have_cursor) return; bool other = false; for (int k = 0; k < nhovered; ++k) if (IsDraggable(hovered[k]) && hovered[k] != self) other = true; if (!other) cursor = 3; }
int main(void)
{
    Item a = { 35, false }, b = { 41, false }, c = { 2, false }; hovered[0] = &a; hovered[1] = &c; nhovered = 2; cursor = 0; f(&a); OK(base == 1 && cursor == 3);
    hovered[2] = &b; nhovered = 3; cursor = 0; f(&a); OK(cursor == 0); have_cursor = false; nhovered = 0; f(&a); OK(base == 3 && cursor == 0);
    if (bad) { printf("0055a740_TEST FAIL\n"); return 1; }
    printf("0055a740_TEST PASS\n");
    return 0;
}
