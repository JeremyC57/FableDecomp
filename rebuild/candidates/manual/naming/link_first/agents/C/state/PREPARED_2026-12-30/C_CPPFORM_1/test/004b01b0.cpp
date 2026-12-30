// Behaviour test for 0x004B01B0, CQuestManager::IsRegionValidInRegionLockingMode(region). It links the row's object.
// The quests are those named in the list of quests between their start and end screens. A region is valid when one of them has it, or when none of them
// has any region; a name that belongs to no active quest counts for nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsRegionValid@12=?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Region { int Id; };
struct Quest { unsigned char Before[0x10]; const Region** First; const Region** Last; const Region** End; unsigned char Between[0x14]; struct Text* Name; };
struct Node { Node* Next; Node* Prev; Quest* Data; void* Info; };
struct Text { const char* Characters; int Length; long References; };
struct Manager { unsigned char Before[0x38]; Node* Quests; unsigned char Between[0x10]; Text** FirstName; Text** LastName; Text** EndNames; };
typedef char QuestLayout[sizeof(Quest) == 0x34 && sizeof(Manager) == 0x58 ? 1 : -1];
extern "C" bool __fastcall IsRegionValid(const Manager* manager, int, const Region* region);

int main()
{
    static Region regions[4];
    const Region* list[4] = { &regions[0], &regions[1], &regions[2], &regions[3] };
    // Active quests: "One" with region 0, "Two" with none, "Six" with regions 1 and 2. The names in the manager's list are other objects with the same text.
    Text names[3] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Six", 3, 1 } }, asked[4] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Six", 3, 1 }, { "Gone", 4, 1 } };
    Quest quests[3];
    std::memset(quests, 0xCD, sizeof quests);
    quests[0].First = list; quests[0].Last = list + 1;
    quests[1].First = quests[1].Last = list;
    quests[2].First = list + 1; quests[2].Last = list + 3;
    Node head, nodes[3];
    std::memset(&head, 0, sizeof head);
    for (int i = 0; i < 3; ++i) { quests[i].Name = &names[i]; nodes[i].Data = &quests[i]; nodes[i].Info = 0; nodes[i].Next = i < 2 ? &nodes[i + 1] : &head; nodes[i].Prev = i ? &nodes[i - 1] : &head; }
    head.Next = &nodes[0]; head.Prev = &nodes[2];
    for (int mask = 0; mask < 16; ++mask) {          // every choice of the four names
        Text* asks[4]; int count = 0;
        for (int i = 0; i < 4; ++i) if (mask & (1 << i)) asks[count++] = &asked[i];
        Manager manager;
        std::memset(&manager, 0xCD, sizeof manager);
        manager.Quests = &head; manager.FirstName = asks; manager.LastName = asks + count; manager.EndNames = asks + 4;
        bool one = (mask & 1) != 0, six = (mask & 4) != 0;
        for (int r = 0; r < 4; ++r) {
            bool expected = (one && r == 0) || (six && (r == 1 || r == 2)) || (!one && !six);
            if (IsRegionValid(&manager, 0, &regions[r]) != expected) { std::printf("004b01b0_TEST FAIL line %d\n", __LINE__); return 1; }
        }
    }
    std::printf("004b01b0_TEST PASS\n");
    return 0;
}
