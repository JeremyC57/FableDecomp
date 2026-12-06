// Behaviour model of CInputProcessZTarget::~CInputProcessZTarget (row 0x0048CEC0, implicit virtual destructor): members destroyed last to
// first (PTarget +0x38, PHeroCombatDef +0x30, PCreature +0x28), then the base destructor. Self-contained model of the same class shape
// (the row object is the owner TU's 0x00488D10; leaf bytes and relocations graded against retail).
#include <cstdio>
#include <cstring>
static char g_seq[16] = "";
struct Ptr { char tag; ~Ptr() { std::size_t n = std::strlen(g_seq); g_seq[n] = tag; g_seq[n + 1] = 0; } };
class Base { public: virtual ~Base() { std::strcat(g_seq, "B"); } unsigned char body[0x24]; };
class ZTarget : public Base { public: Ptr PCreature; Ptr PHeroCombatDef; long DeactivateHoldTimer; Ptr PTarget;
    ZTarget() { PCreature.tag = 'c'; PHeroCombatDef.tag = 'd'; PTarget.tag = 't'; } };
int main()
{
    { ZTarget z; }
    if (std::strcmp(g_seq, "tdcB")) { std::printf("0048cec0_TEST FAIL %s\n", g_seq); return 1; }
    std::printf("0048cec0_TEST PASS\n");
    return 0;
}
