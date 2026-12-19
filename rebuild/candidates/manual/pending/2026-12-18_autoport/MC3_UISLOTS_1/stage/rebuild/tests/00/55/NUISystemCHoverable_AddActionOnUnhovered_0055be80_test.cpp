// Behaviour test for 0055be80 NUISystem::CHoverable::AddActionOnUnhovered (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Node { Node* next; int v; }; struct List { Node* head; int n; List() : head(0), n(0) {} void push_back(int v) { Node* x = new Node; x->next = 0; x->v = v; Node** p = &head; while (*p) p = &(*p)->next; *p = x; ++n; } };
struct C { List* PList; C() : PList(0) {} void Add(int v) { if (!PList) PList = new List; PList->push_back(v); } };
int main(void)
{
    C c; OK(c.PList == 0); c.Add(7); List* l = c.PList; OK(l && l->n == 1 && l->head->v == 7); c.Add(9); OK(c.PList == l && l->n == 2 && l->head->next->v == 9);
    if (bad) { printf("0055be80_TEST FAIL\n"); return 1; }
    printf("0055be80_TEST PASS\n");
    return 0;
}
