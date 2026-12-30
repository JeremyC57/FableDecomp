// Behaviour test for 0x004B1110: CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const -- whether one of the quests between the two screens has a card that is no vignette
// Every state of up to three quests: no card, a dead one, one without the component 0x6C, a vignette, a quest.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QBE_NXZ")
struct Entry { long type; void* component; };
static void SetMap(unsigned char* thing, Entry* entry, int count) { At<Entry*>(thing, 0x44) = entry; At<Entry*>(thing, 0x48) = entry + count; At<Entry*>(thing, 0x4C) = entry + count; memset(thing + 0x50, 0, 4); }
static void SetBit(unsigned char* thing, int type, bool on) { unsigned char mask = (unsigned char)(1 << (type & 7)); if (on) thing[0x20 + type / 8] |= mask; else thing[0x20 + type / 8] &= ~mask; }
static unsigned char g_manager[0x60], g_card[3][0xA0]; static long g_name[3], g_component[3][3]; static int g_state[3], g_asked;
extern "C" void* __fastcall Card(const void* self, void*, const void* name) { int i = (const long*)name - g_name; CHECK(self == g_manager && i == g_asked && i < 3); ++g_asked; return g_state[i] ? g_card[i] : 0; }
extern "C" bool __fastcall Vignette(const void* self) { int i = g_asked - 1; CHECK(self == &g_component[i][1] && g_state[i] >= 3); return g_state[i] == 3; }
#pragma comment(linker, "/alternatename:?GetActiveQuestCardFromScriptName@CQuestManager@@QBEPAVCThing@@ABVCCharString@@@Z=@Card@12")
#pragma comment(linker, "/alternatename:?IsVignette@CTCQuestCard@@QBE_NXZ=@Vignette@4")
int main()
{
    char* const level = Here();
    Entry entry[3][3]; for (int count = 0; count <= 3; ++count) for (int all = 0; all < 125; ++all) {
        int i, want = -1, k = all; for (i = 0; i < 3; ++i, k /= 5) { g_state[i] = k % 5; memset(g_card[i], g_state[i] == 2 ? 0xFE : 0, 0xA0); g_card[i][0x91] = (unsigned char)(g_state[i] == 1 ? 1 : 0xFE); SetBit(g_card[i], 0x6C, g_state[i] != 2); for (int e = 0; e < 3; ++e) { entry[i][e].type = 0x6B + e; entry[i][e].component = &g_component[i][e]; } SetMap(g_card[i], entry[i], 3); if (i < count && want < 0 && g_state[i] == 4) want = i; }
        At<long*>(g_manager, 0x4C) = g_name; At<long*>(g_manager, 0x50) = g_name + count; g_asked = 0; Dirty(); CHECK(Function(g_manager) == (want >= 0) && g_asked == (want >= 0 ? want + 1 : count));
    }
    CHECK(Here() == level);
    printf(g_fails ? "004b1110_TEST FAIL\n" : "004b1110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
