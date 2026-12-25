// behaviour test for 0x0045FEDE: CSpecialAbilitiesPhysicalShieldDef::Copy hands this and the source object to CSpecialAbilitiesPhysicalShieldDef::operator=
// The class is a model that is never constructed (no class table); its operator= is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>

class CDefClassBase;
class CSpecialAbilitiesPhysicalShieldDef { public:
    virtual void Copy(const CDefClassBase* other);
    CSpecialAbilitiesPhysicalShieldDef& operator=(const CSpecialAbilitiesPhysicalShieldDef& other);
};

static int g_calls = 0;
static const void* g_this = 0;
static const void* g_other = 0;
CSpecialAbilitiesPhysicalShieldDef& CSpecialAbilitiesPhysicalShieldDef::operator=(const CSpecialAbilitiesPhysicalShieldDef& other)
{
    ++g_calls; g_this = this; g_other = &other;
    return *this;
}

static unsigned long g_dst[4];
static unsigned long g_src[4];

int main()
{
    ((CSpecialAbilitiesPhysicalShieldDef*)(g_dst))->CSpecialAbilitiesPhysicalShieldDef::Copy((const CDefClassBase*)(g_src));
    if (g_calls == 1 && g_this == (const void*)g_dst && g_other == (const void*)g_src) {
        std::printf("OK_0045fede_THUNK\n");
        return 0;
    }
    std::printf("FAIL_0045fede calls=%d\n", g_calls);
    return 1;
}
