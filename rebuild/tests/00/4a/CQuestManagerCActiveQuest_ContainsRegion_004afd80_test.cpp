// Behaviour test for 0x004AFD80, CQuestManager::CActiveQuest::ContainsRegion(region). It links the row's object.
// A region is in the list when its address is, not when its contents are the same; the search stops at the end of the list.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ContainsRegion@12=?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Region { int Id; };
struct Quest { unsigned char Before[0x10]; const Region** First; const Region** Last; const Region** End; unsigned char Between[0x14]; struct Text* Name; };
struct Node { Node* Next; Node* Prev; Quest* Data; void* Info; };
struct Text { const char* Characters; int Length; long References; };
struct Manager { unsigned char Before[0x38]; Node* Quests; unsigned char Between[0x10]; Text** FirstName; Text** LastName; Text** EndNames; };
typedef char QuestLayout[sizeof(Quest) == 0x34 && sizeof(Manager) == 0x58 ? 1 : -1];
extern "C" bool __fastcall ContainsRegion(const Quest* quest, int, const Region* region);

int main()
{
    static Region regions[12];   // all with the same contents
    const Region* list[12];
    for (int i = 0; i < 12; ++i) list[i] = &regions[i];
    for (int count = 0; count < 12; ++count) {
        Quest quest, same;
        std::memset(&quest, 0xCD, sizeof quest);
        quest.First = list; quest.Last = list + count; quest.End = list + 12; same = quest;
        for (int i = 0; i < 12; ++i) if (ContainsRegion(&quest, 0, &regions[i]) != (i < count)) { std::printf("004afd80_TEST FAIL line %d\n", __LINE__); return 1; }
        if (std::memcmp(&quest, &same, sizeof same)) { std::printf("004afd80_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("004afd80_TEST PASS\n");
    return 0;
}
