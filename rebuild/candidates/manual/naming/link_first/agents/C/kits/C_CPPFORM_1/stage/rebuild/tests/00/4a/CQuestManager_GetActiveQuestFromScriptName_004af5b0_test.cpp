// Behaviour test for 0x004AF5B0, CQuestManager::GetActiveQuestFromScriptName(name) const. It links the row's object.
// The first active quest with that name is returned, null when none has it. Names are equal when they share one text object, or when length and characters
// are the same; a name without a text object equals only another one without.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Find@12=?GetActiveQuestFromScriptName@CQuestManager@@QBEPAVCActiveQuest@1@ABVCCharString@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Text { const char* Characters; int Length; long References; };
struct Quest { unsigned char Before[0x30]; Text* Name; };
struct Node { Node* Next; Node* Prev; Quest* Data; void* Info; };
struct Manager { unsigned char Before[0x38]; Node* Quests; };
extern "C" Quest* __fastcall Find(const Manager* manager, int, Text* const* name);

int main()
{
    // Quest 3 has the name of quest 0 in another object; quest 4 has no text object.
    Text names[4] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Twofold", 7, 1 }, { "One", 3, 1 } };
    Quest quests[5]; Node head, nodes[5];
    std::memset(quests, 0xCD, sizeof quests); std::memset(&head, 0, sizeof head);
    for (int i = 0; i < 5; ++i) quests[i].Name = i < 4 ? &names[i] : 0;
    Text asked[6] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Twofold", 7, 1 }, { "two", 3, 1 }, { "Twofold", 3, 1 }, { "Gone", 4, 1 } };
    Text* asks[8] = { &asked[0], &asked[1], &asked[2], &asked[3], &asked[4], &asked[5], 0, &names[3] };   // the last one is the very object of quest 3
    const char* const text[8] = { "One", "Two", "Twofold", "two", "", "Gone", "", "One" };
    for (int count = 0; count <= 5; ++count) for (int start = 0; start + count <= 5; ++start) {           // every run of the five quests, the empty list too
        for (int i = 0; i < count; ++i) { nodes[i].Data = &quests[start + i]; nodes[i].Info = 0; nodes[i].Next = i + 1 < count ? &nodes[i + 1] : &head; nodes[i].Prev = i ? &nodes[i - 1] : &head; }
        head.Next = count ? &nodes[0] : &head; head.Prev = count ? &nodes[count - 1] : &head;
        Manager manager; std::memset(&manager, 0xCD, sizeof manager); manager.Quests = &head; Manager before = manager;
        for (int a = 0; a < 8; ++a) {
            if (a == 4) continue;                                                                        // see below
            Quest* expected = 0;
            for (int i = start; i < start + count && !expected; ++i) if (asks[a] ? quests[i].Name && !std::strcmp(quests[i].Name->Characters, text[a]) : !quests[i].Name) expected = &quests[i];
            if (Find(&manager, 0, &asks[a]) != expected) { std::printf("004af5b0_TEST FAIL line %d\n", __LINE__); return 1; }
        }
        if (Find(&manager, 0, &asks[4])) { std::printf("004af5b0_TEST FAIL line %d\n", __LINE__); return 1; }   // length 3, longer text: neither "Two" nor "Twofold"
        if (std::memcmp(&manager, &before, sizeof manager)) { std::printf("004af5b0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("004af5b0_TEST PASS\n");
    return 0;
}
