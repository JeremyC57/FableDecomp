// Behaviour test for 0x004AFDD0, CQuestManager::IsActiveQuestInRegion(region). It links the row's object.
// It is true when any quest of the list of active quests has the region, wherever that quest stands, and false for an empty list.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsActiveQuestInRegion@12=?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Region { int Id; };
struct Quest { unsigned char Before[0x10]; const Region** First; const Region** Last; const Region** End; unsigned char Between[0x14]; struct Text* Name; };
struct Node { Node* Next; Node* Prev; Quest* Data; void* Info; };
struct Text { const char* Characters; int Length; long References; };
struct Manager { unsigned char Before[0x38]; Node* Quests; unsigned char Between[0x10]; Text** FirstName; Text** LastName; Text** EndNames; };
typedef char QuestLayout[sizeof(Quest) == 0x34 && sizeof(Manager) == 0x58 ? 1 : -1];
extern "C" bool __fastcall IsActiveQuestInRegion(const Manager* manager, int, const Region* region);

int main()
{
    static Region regions[7];
    const Region* list[7];
    for (int i = 0; i < 7; ++i) list[i] = &regions[i];
    Quest quests[3];
    std::memset(quests, 0xCD, sizeof quests);
    quests[0].First = list; quests[0].Last = list + 2;           // regions 0 and 1
    quests[1].First = quests[1].Last = list + 2;                 // none
    quests[2].First = list + 2; quests[2].Last = list + 6;       // regions 2 to 5
    for (int count = 0; count <= 3; ++count) {
        Node head, nodes[3]; Manager manager;
        std::memset(&manager, 0xCD, sizeof manager); std::memset(&head, 0, sizeof head);
        manager.Quests = &head;
        Node* last = &head;
        for (int i = 0; i < count; ++i) { nodes[i].Data = &quests[i]; nodes[i].Info = 0; nodes[i].Prev = last; last->Next = &nodes[i]; last = &nodes[i]; }
        last->Next = &head; head.Prev = last;
        for (int r = 0; r < 7; ++r) if (IsActiveQuestInRegion(&manager, 0, &regions[r]) != ((count > 0 && r < 2) || (count > 2 && r > 1 && r < 6))) { std::printf("004afdd0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("004afdd0_TEST PASS\n");
    return 0;
}
