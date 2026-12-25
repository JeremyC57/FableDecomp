// behaviour test for 0x004600C6: CSpecialAbilitiesDrainLifeDef::Copy hands this and the source object to CSpecialAbilitiesDrainLifeDef::operator=
// The class is a model that is never constructed (no class table); its operator= is a stub here.
#include <cstdio>

class CDefClassBase;
class CSpecialAbilitiesDrainLifeDef { public:
    virtual void Copy(const CDefClassBase* other);
    CSpecialAbilitiesDrainLifeDef& operator=(const CSpecialAbilitiesDrainLifeDef& other);
};

static int g_calls = 0;
static const void* g_this = 0;
static const void* g_other = 0;
CSpecialAbilitiesDrainLifeDef& CSpecialAbilitiesDrainLifeDef::operator=(const CSpecialAbilitiesDrainLifeDef& other)
{
    ++g_calls; g_this = this; g_other = &other;
    return *this;
}

static unsigned long g_dst[4];
static unsigned long g_src[4];

int main()
{
    ((CSpecialAbilitiesDrainLifeDef*)(g_dst))->CSpecialAbilitiesDrainLifeDef::Copy((const CDefClassBase*)(g_src));
    if (g_calls == 1 && g_this == (const void*)g_dst && g_other == (const void*)g_src) {
        std::printf("PASS_004600c6\n");
        return 0;
    }
    std::printf("FAIL_004600c6 calls=%d\n", g_calls);
    return 1;
}
