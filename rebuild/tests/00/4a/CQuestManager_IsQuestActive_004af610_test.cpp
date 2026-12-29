// Behaviour test for 0x004AF610 CQuestManager::IsQuestActive, linked with the row's own object: the list of active quests is read from its first node to the head node, a quest
// counts by the text of its name.
#pragma comment(linker, "/alternatename:@Row@12=?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
struct SQuest { unsigned long Rest[12]; SText* Name; unsigned long Behind; };                               // CActiveQuest: QuestName +0x30
struct SListNode { SListNode* Next; SListNode* Previous; SQuest* Data; void* Info; };
struct SManager { unsigned long Rest[14]; SListNode* Quests; unsigned long Behind; };                       // ActiveQuests +0x38
extern "C" bool __fastcall Row(const SManager* self, int, SText* const* name);
static SListNode h, n[4]; static SQuest q[4]; static SManager m;
static void List(int count)
{
    h.Next = &h; h.Previous = &h; h.Data = 0;                                                               // the head node has no quest
    for (int i = 0; i < count; ++i) { n[i].Data = &q[i]; n[i].Next = &h; n[i].Previous = h.Previous; h.Previous->Next = &n[i]; h.Previous = &n[i]; }
}
int main()
{
    SText a, b, c, d, same, shorter, longer, other, fake;
    Text(a, "QUEST_A"); Text(b, "QUEST_B"); Text(c, "QUEST_C"); Text(d, "QUEST_D"); Text(same, "QUEST_C"); Text(shorter, "QUEST_"); Text(longer, "QUEST_CC"); Text(other, "QUEST_X");
    Text(fake, "QUEST_C"); fake.Length = 8;
    memset(&m, 0x55, sizeof(m)); m.Quests = &h; memset(q, 0x55, sizeof(q));
    q[0].Name = &a; q[1].Name = &b; q[2].Name = &c; q[3].Name = &d;
    for (int count = 0; count <= 4; ++count) {
        List(count); SText* all[4] = { &a, &b, &c, &d };
        for (int i = 0; i < 4; ++i) NEED(Row(&m, 0, &all[i]) == (i < count));
        SText* key = &same; NEED(Row(&m, 0, &key) == (count > 2));                                          // the same letters in another block
        SText* no[4] = { &shorter, &longer, &other, 0 };
        for (int k = 0; k < 4; ++k) NEED(!Row(&m, 0, &no[k]));
        key = &fake; NEED(!Row(&m, 0, &key));                                                              // another length: not equal, whatever the text says
    }
    q[1].Name = 0; SText* none = 0; NEED(Row(&m, 0, &none)); SText* key = &c; NEED(Row(&m, 0, &key));        // two names without text data are equal
    return Done("004af610_TEST PASS");
}
