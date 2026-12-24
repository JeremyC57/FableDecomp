#include <stdio.h>
#include <string.h>

struct CPerItemData { unsigned char Augmentations[0xc]; long NumberOfKills, TimeWielded, BestTrophyWitnessesAheadToDate; bool QuestPersistent; };
struct CItem
{
    long ItemType, NumberOfItems;
    CPerItemData* PPerItemData_Data;
    bool IsQuestPersistentFlagSet() const;
};

bool CItem::IsQuestPersistentFlagSet() const
{
    if (PPerItemData_Data)
        return PPerItemData_Data->QuestPersistent;
    return true;
}

static unsigned char call_it(const CItem* self)
{
    bool r = self->IsQuestPersistentFlagSet();
    unsigned char b;
    memcpy(&b, &r, 1);
    return b;
}

int main()
{
    // Case 1: no data of its own -> true
    CItem a;
    a.PPerItemData_Data = 0;
    if (call_it(&a) != 1) { printf("FAIL case1\n"); return 1; }

    // Case 2: flag set -> 1
    CPerItemData d;
    d.QuestPersistent = true;
    CItem b;
    b.PPerItemData_Data = &d;
    if (call_it(&b) != 1) { printf("FAIL case2\n"); return 1; }

    // Case 3: flag clear -> 0
    d.QuestPersistent = false;
    if (call_it(&b) != 0) { printf("FAIL case3\n"); return 1; }

    // Case 4: the flag byte is returned as it stands, not normalized
    unsigned char raw = 0x18;
    memcpy(&d.QuestPersistent, &raw, 1);
    if (call_it(&b) != 0x18) { printf("FAIL case4\n"); return 1; }

    printf("OK_0x005bc746\n");
    return 0;
}
