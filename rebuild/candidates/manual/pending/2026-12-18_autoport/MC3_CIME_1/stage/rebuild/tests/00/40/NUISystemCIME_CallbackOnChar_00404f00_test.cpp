// Behaviour test for 00404f00 NUISystem::CIME::Callback_OnChar (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Box { unsigned short last; int calls; void AddCharacter(unsigned short c) { last = c; ++calls; } }; static Box *editBox = 0;
static void f(unsigned short c) { if (editBox) editBox->AddCharacter(c); }
int main(void)
{
    Box b; b.last = 0; b.calls = 0; f(65); OK(b.calls == 0); editBox = &b; f(66); OK(b.calls == 1 && b.last == 66);
    if (bad) { printf("00404f00_TEST FAIL\n"); return 1; }
    printf("00404f00_TEST PASS\n");
    return 0;
}
