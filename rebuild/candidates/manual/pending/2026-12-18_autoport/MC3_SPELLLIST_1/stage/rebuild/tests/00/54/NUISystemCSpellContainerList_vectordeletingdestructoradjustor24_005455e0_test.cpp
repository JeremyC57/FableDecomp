// Behaviour test for 005455e0 NUISystem::CSpellContainerList adjustor thunk (plain C++98 model): a call through the sub-object at +0x18
// reaches the deleting destructor with the full object's address.
#include <stdio.h>
static void* seen = 0;
static void* Deleting(char* self, unsigned flags) { (void)flags; seen = self; return self; }
static void* Thunk(char* sub, unsigned flags) { return Deleting(sub - 0x18, flags); }
int main(void)
{
    char object[0x1a8];
    if (Thunk(object + 0x18, 1) != object || seen != object) { printf("005455e0_TEST FAIL\n"); return 1; }
    printf("005455e0_TEST PASS\n");
    return 0;
}
