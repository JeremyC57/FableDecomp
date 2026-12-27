#include <cstdio>
class CCombatAction_StrikeResponseJackOfBladesIntoRush { public:
    virtual bool IsToUseRotationInAnimation() const;
};
bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToUseRotationInAnimation() const
{
    return false;
}
int main()
{
    CCombatAction_StrikeResponseJackOfBladesIntoRush action;
    const CCombatAction_StrikeResponseJackOfBladesIntoRush* p = &action;
    if (p->IsToUseRotationInAnimation() == false) { std::printf("AUTO_TINY_008c3a80_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_008c3a80_TEST FAIL\n");
    return 1;
}
