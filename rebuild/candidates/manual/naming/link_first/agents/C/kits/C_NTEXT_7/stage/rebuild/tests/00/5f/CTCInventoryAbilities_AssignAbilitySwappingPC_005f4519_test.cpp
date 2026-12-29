// Behaviour test for 0x005F4519: CTCInventoryAbilities::AssignAbilitySwappingPC -- assigns an ability to a slot, swaps with the slot it came from and frees a second copy in the paired slot
// Every combination of three abilities in six slots, against the rule written out below: slots 2n and 2n + 1 are a pair.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long ability, unsigned long slot, long from_slot, void* slot_component, void* from_component);
#pragma comment(linker, "/alternatename:@Function@28=?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z")
static unsigned char g_self[0x200]; static long g_slots[6]; static char g_a, g_b;
static const char* Name(void* component) { return component == &g_a ? "a" : component == &g_b ? "b" : "?"; }
static void Say(char what, long ability, long slot, void* component) { char text[40]; sprintf(text, "%c%ld,%ld%s", what, ability, slot, Name(component)); Log(text); }
extern "C" void __fastcall Unassign(void* self, void*, unsigned long slot, void* component) { CHECK(self == g_self); Say('-', 0, slot, component); }
extern "C" void __fastcall Assign(void* self, void*, long ability, unsigned long slot, void* component) { CHECK(self == g_self); Say('+', ability, slot, component); }
#pragma comment(linker, "/alternatename:?UnAssignAbilityPC@CTCInventoryAbilities@@QAEXKPAVCComponent@NUISystem@@@Z=@Unassign@16")
#pragma comment(linker, "/alternatename:?AssignAbilityPC@CTCInventoryAbilities@@QAEXJKPAVCComponent@NUISystem@@@Z=@Assign@20")
int main()
{
    for (int count = 1; count <= 6; ++count) for (int fill = 0; fill < 729; ++fill) for (int slot = 0; slot < count; ++slot) for (int from = -1; from < 6; ++from) {
        int i, k = fill; for (i = 0; i < 6; ++i, k /= 3) g_slots[i] = k % 3; At<long*>(g_self, 0x17C) = g_slots; At<long*>(g_self, 0x180) = g_slots + count; const long ability = 1;
        char want[128], text[40]; want[0] = 0; long now = g_slots[slot]; int pair = -1; if (!(slot & 1) && slot < count - 1) pair = slot + 1; else if (slot > 0) pair = slot - 1;      // the last slot of an odd number looks back
        if (pair >= 0) { if (!now && from == pair) { sprintf(text, "-0,%db ", from); strcat(want, text); } else if (g_slots[pair] == ability) { sprintf(text, "-0,%da ", slot); strcat(want, text); } }
        if (now) { sprintf(text, "+%ld,%db ", now, from); strcat(want, text); }
        sprintf(text, "+1,%da ", slot); strcat(want, text);
        Function(g_self, 0, ability, slot, from, &g_a, &g_b); EXPECT(want);
    }
    printf(g_fails ? "005f4519_TEST FAIL\n" : "005f4519_TEST PASS\n");
    return g_fails ? 1 : 0;
}
