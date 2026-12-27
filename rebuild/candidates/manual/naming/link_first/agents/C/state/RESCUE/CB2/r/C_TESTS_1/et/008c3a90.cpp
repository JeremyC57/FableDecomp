#include <cstdio>
class CCombatAction_StrikeResponseJackOfBladesIntoRush { public:
    virtual bool IsToCauseRecoil() const;
};
bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToCauseRecoil() const
{
    return false;
}
int main()
{
    CCombatAction_StrikeResponseJackOfBladesIntoRush action;
    const CCombatAction_StrikeResponseJackOfBladesIntoRush* p = &action;
    if (p->IsToCauseRecoil() == false) { std::printf("AUTO_TINY_008c3a90_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_008c3a90_TEST FAIL\n");
    return 1;
}
