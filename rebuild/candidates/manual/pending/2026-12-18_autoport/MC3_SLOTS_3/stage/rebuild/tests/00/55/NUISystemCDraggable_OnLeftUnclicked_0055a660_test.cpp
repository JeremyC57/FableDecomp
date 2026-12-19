// Behaviour test for 0055a660 NUISystem::CDraggable::OnLeftUnclicked (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Item { int type; bool dragged; }; static int cursor = 0; /* 1 hand, 2 closed hand, 3 pointer */
static Item* hovered[4]; static int nhovered = 0;
static bool IsDraggable(const Item* i) { return i->type == 35 || i->type == 41; }
static void* dropped = 0; static int on_dropped = 0, on_nowhere = 0, base = 0; static bool target_takes = false;
static void SetEvent() { if (target_takes) dropped = 0; }
static void f(void* self, bool was_dragged) { if (was_dragged) { dropped = self; ++on_dropped; SetEvent(); if (dropped) ++on_nowhere; } bool any = false; for (int k = 0; k < nhovered; ++k) if (IsDraggable(hovered[k])) any = true; cursor = !any ? 3 : 1; ++base; }
int main(void)
{
    int self = 0; Item a = { 35, false }; nhovered = 0; f(&self, false); OK(on_dropped == 0 && cursor == 3 && base == 1);
    f(&self, true); OK(on_dropped == 1 && on_nowhere == 1); target_takes = true; hovered[0] = &a; nhovered = 1; f(&self, true); OK(on_dropped == 2 && on_nowhere == 1 && cursor == 1 && base == 3);
    if (bad) { printf("0055a660_TEST FAIL\n"); return 1; }
    printf("0055a660_TEST PASS\n");
    return 0;
}
