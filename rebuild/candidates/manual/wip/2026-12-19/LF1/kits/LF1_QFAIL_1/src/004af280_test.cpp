// Behaviour test for CQuestManager::IsQuestFailed (0x004AF280): portable model of the row (always false, the name is not read).
#include <cstdio>
class CCharString { public: const char* p; };
class CQuestManagerModel { public: int pad; bool IsQuestFailed(const CCharString& quest_name) const; };
bool CQuestManagerModel::IsQuestFailed(const CCharString& quest_name) const
{
    return false;
}
int main()
{
    CQuestManagerModel qm; CCharString name; name.p = "Q_Test";
    if (!qm.IsQuestFailed(name)) { std::printf("AUTO_TINY_004af280_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_004af280_TEST FAIL\n");
    return 1;
}
