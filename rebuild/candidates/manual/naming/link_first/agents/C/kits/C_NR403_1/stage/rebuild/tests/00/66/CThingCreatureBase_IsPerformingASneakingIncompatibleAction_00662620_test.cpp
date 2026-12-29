// Behaviour test for 0x00662620 CThingCreatureBase::IsPerformingASneakingIncompatibleAction() const, linked with the object of the row: true when there
// is a current action (+0x100) that is not finished (+0x61) and whose slot 55, PreventSneaking, says so. The slot is asked only then, once.
#include <cstdio>
#include <cstring>

class CThingCreatureBase { public: bool IsPerformingASneakingIncompatibleAction() const; };
static int g_asked = 0; static int g_other = 0; static const void* g_action = 0; static bool g_answer = false;
class CSlots { public:                                                      // stands for the class table of an action
    void Other() { ++g_other; }
    bool Prevent() { ++g_asked; g_action = this; return g_answer; }
};
static unsigned char action[0x80], keep_action[0x80], creature[0x120], keep_creature[0x120];
static void* table[80];
static int Fail(int line) { std::printf("FAIL line %d asked %d other %d\n", line, g_asked, g_other); return 1; }
static bool Run(bool there, unsigned char finished, bool answer, bool result, int asked)
{
    unsigned i; union { void (CSlots::*Method)(); void* Address; } other; union { bool (CSlots::*Method)(); void* Address; } prevent;
    other.Method = &CSlots::Other; prevent.Method = &CSlots::Prevent;
    for (i = 0; i < 80; ++i) table[i] = other.Address;
    table[55] = prevent.Address;
    for (i = 0; i < sizeof action; ++i) action[i] = (unsigned char)(finished ? 0 : 0xA5);        // the bytes around the flag say the opposite
    for (i = 0; i < sizeof creature; ++i) creature[i] = (unsigned char)(i * 7 + 3);
    *(void**)action = table; action[0x61] = finished;
    *(void**)(creature + 0x100) = there ? action : 0;
    std::memcpy(keep_action, action, sizeof action); std::memcpy(keep_creature, creature, sizeof creature);
    g_asked = g_other = 0; g_action = 0; g_answer = answer;
    if (((const CThingCreatureBase*)creature)->IsPerformingASneakingIncompatibleAction() != result) return false;
    return g_asked == asked && g_other == 0 && (asked == 0 || g_action == action)
        && std::memcmp(keep_action, action, sizeof action) == 0 && std::memcmp(keep_creature, creature, sizeof creature) == 0;
}
int main()
{
    if (!Run(false, 0, true, false, 0)) return Fail(__LINE__);               // no action
    if (!Run(true, 1, true, false, 0)) return Fail(__LINE__);                // the action is finished
    if (!Run(true, 0, false, false, 1)) return Fail(__LINE__);               // it does not mind sneaking
    if (!Run(true, 0, true, true, 1)) return Fail(__LINE__);
    std::printf("00662620_TEST PASS\n");
    return 0;
}
