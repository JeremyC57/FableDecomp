// Behaviour test for 00d04760 CEntityScriptBinding<NScript::CQ_BanditCampBossBattleScript>::GetEntityScriptName (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct B { const char* EntityScriptName; const char* const& Get() const { return EntityScriptName; } };
int main(void)
{
    B b; b.EntityScriptName = "Q_X"; OK(&b.Get() == &b.EntityScriptName);
    if (bad) { printf("00d04760_TEST FAIL\n"); return 1; }
    printf("00d04760_TEST PASS\n");
    return 0;
}
