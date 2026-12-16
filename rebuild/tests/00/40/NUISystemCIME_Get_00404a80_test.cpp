#include <cstdio>

namespace NUISystem {
class CIME {
public:
    unsigned char _body[0x54];
    static CIME& __fastcall Get();
};
}
NUISystem::CIME gIME = {};

int main()
{
    NUISystem::CIME& r = NUISystem::CIME::Get();
    if ((void*)&r == (void*)&gIME) {
        std::printf("CEngineInternalPrimitiveBase_00404a80_TEST PASS\n");
        return 0;
    }
    std::printf("FAIL\n");
    return 1;
}
