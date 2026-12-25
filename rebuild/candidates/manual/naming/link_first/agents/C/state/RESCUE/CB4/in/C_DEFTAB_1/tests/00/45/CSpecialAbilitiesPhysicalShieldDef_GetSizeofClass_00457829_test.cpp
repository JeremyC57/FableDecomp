// behaviour test for 0x00457829: CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass gives 0x148
// The class is a model that is never constructed (no class table).
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>

class CSpecialAbilitiesPhysicalShieldDef { public:
    virtual unsigned long GetSizeofClass();
};

static unsigned long g_object[2];

int main()
{
    unsigned long r = ((CSpecialAbilitiesPhysicalShieldDef*)(g_object))->CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass();
    if (r != 0x148u) {
        std::printf("FAIL_00457829 got %lu\n", r);
        return 1;
    }
    std::printf("CSpecialAbilitiesPhysicalShieldDef_00457829_TEST PASS\n");
    return 0;
}
