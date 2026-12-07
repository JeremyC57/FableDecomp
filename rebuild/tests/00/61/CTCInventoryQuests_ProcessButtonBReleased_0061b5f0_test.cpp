#include <cstdio>
// Behaviour of CTCInventoryQuests::ProcessButtonBReleased (0x0061B5F0): with ActiveTestQuestMode (+0x157) set, the selected test quest is
// deactivated first; the base B handling always runs.
struct CInventoryBase { int base_calls; void ProcessButtonBReleased() { ++base_calls; } };
struct CQuests : CInventoryBase {
    bool ActiveTestQuestMode; int deactivate_calls;
    void DeactivateSelectedTestQuest() { ++deactivate_calls; }
    void ProcessButtonBReleased() { if (ActiveTestQuestMode) DeactivateSelectedTestQuest(); CInventoryBase::ProcessButtonBReleased(); }
};
int main() {
    CQuests o1; o1.ActiveTestQuestMode = false; o1.deactivate_calls = 0; o1.base_calls = 0;
    o1.ProcessButtonBReleased();
    bool ok1 = (o1.deactivate_calls == 0 && o1.base_calls == 1);
    CQuests o2; o2.ActiveTestQuestMode = true; o2.deactivate_calls = 0; o2.base_calls = 0;
    o2.ProcessButtonBReleased();
    bool ok2 = (o2.deactivate_calls == 1 && o2.base_calls == 1);
    if (ok1 && ok2) { printf("PROCESSB_OK\n"); return 0; }
    printf("FAIL\n");
    return 1;
}
