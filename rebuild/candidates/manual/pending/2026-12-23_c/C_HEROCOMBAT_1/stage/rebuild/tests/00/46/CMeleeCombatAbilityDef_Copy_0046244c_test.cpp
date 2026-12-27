// behaviour test for 0x0046244C: CMeleeCombatAbilityDef::Copy forwards to CMeleeCombatAbilityDef::operator= with this and the source object
// The test calls the row's member on static storage; no object of the class is made. The assignment (0x00462451) is supplied here.
#include <cstdio>

class CDefClassBase;
class CMeleeCombatAbilityDef { public:
    virtual void Copy(const CDefClassBase* other);
    CMeleeCombatAbilityDef& operator=(const CMeleeCombatAbilityDef& other);
};

static int g_calls = 0;
static const void* g_this = 0;
static const void* g_other = 0;
CMeleeCombatAbilityDef& CMeleeCombatAbilityDef::operator=(const CMeleeCombatAbilityDef& other)
{
    ++g_calls; g_this = this; g_other = &other;
    return *this;
}

static unsigned long g_dst[4];
static unsigned long g_src[4];

int main()
{
    ((CMeleeCombatAbilityDef*)(g_dst))->CMeleeCombatAbilityDef::Copy((const CDefClassBase*)(g_src));
    if (g_calls == 1 && g_this == (const void*)g_dst && g_other == (const void*)g_src) {
        std::printf("PASS_0046244c\n");
        return 0;
    }
    std::printf("FAIL_0046244c calls=%d\n", g_calls);
    return 1;
}
