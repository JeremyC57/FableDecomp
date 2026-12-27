#include <cstdio>
class CCombatAction_StrikeResponseJackOfBladesIntoRush { public:
    virtual bool IsToEvadeAllHits() const;
};
bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToEvadeAllHits() const
{
    return true;
}
int main()
{
    CCombatAction_StrikeResponseJackOfBladesIntoRush action;
    const CCombatAction_StrikeResponseJackOfBladesIntoRush* p = &action;
    if (p->IsToEvadeAllHits() == true) { std::printf("AUTO_TINY_008c3a70_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_008c3a70_TEST FAIL\n");
    return 1;
}
