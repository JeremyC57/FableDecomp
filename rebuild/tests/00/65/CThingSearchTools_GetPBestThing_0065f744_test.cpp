// Behaviour test for 0x0065F744: CThingSearchTools::GetPBestThing(filter, compare, thing) const -- the nearest creature with a mind that is in the scans and has the component
// Every state byte, type flags with one bit missing, the answers of the filter, distances in every order, the empty list. The comparison and the scan test of the same object run with it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self, void*, const void* filter, const float* compare, void** thing);
#pragma comment(linker, "/alternatename:@Function@20=??$GetPBestThing@VCThingFilter_HasTC@@VCThingCompare_Nearest@@VCThingAICreature@@@CThingSearchTools@@QBE_NABVCThingFilter_HasTC@@ABVCThingCompare_Nearest@@PAPAVCThingAICreature@@@Z")
struct Node { Node *next, *prev; unsigned char* thing; }; static unsigned char g_thing[4][0xA0]; static float g_pos[4][3]; static long g_tools, g_filter; static Node* g_list; static int g_pass;
extern "C" void* __fastcall Classes(const void* self) { CHECK(self == &g_tools); return &g_list; }
extern "C" bool __fastcall HasTC(const void* self, void*, const unsigned char* thing) { const int i = (thing - g_thing[0]) / 0xA0; char text[8]; CHECK(self == &g_filter); sprintf(text, "%d", i); Log(text); return (g_pass >> i & 1) != 0; }
extern "C" const float* __fastcall Position(const unsigned char* thing) { return g_pos[(thing - g_thing[0]) / 0xA0]; }
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@Classes@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@HasTC@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Position@4")
int main()
{
    char* const level = Here();
    static const float compare[3] = { 10.0f, -20.0f, 5.0f }; static const unsigned long flags[8] = { 0x1F, 0xFFFFFFFF, 0x1E, 0x1D, 0x1B, 0x17, 0x0F, 0xFFFFFF00 }; Node head, node[4]; int i; g_list = &head;
    for (int round = 0; round < 256 * 5; ++round) {
        const int count = round < 256 ? 4 : round % 5; Node* last = &head; for (i = 0; i < count; ++i) { node[i].thing = g_thing[i]; last->next = &node[i]; node[i].prev = last; last = &node[i]; } last->next = &head; head.prev = last;
        char want[80]; int best = -1; want[0] = 0; g_pass = round < 256 ? 15 : round >> 3 & 15;
        for (i = 0; i < 4; ++i) {
            const int state = round < 256 ? (round + i * 85) & 255 : 0x8C | (i & 1) << 4; const unsigned long type = round < 512 ? 0x1F : flags[(round >> 4) + i & 7]; const int far = (round * 7 + i * (round / 5 + 3)) % 4;
            memset(g_thing[i], round & 1 ? 0xFF : 0, 0xA0); g_thing[i][0x91] = (unsigned char)state; At<unsigned long>(g_thing[i], 0x6C) = type; for (int k = 0; k < 3; ++k) g_pos[i][k] = compare[k]; g_pos[i][(round / 3 + i) % 3] += (round >> i & 1 ? -1.0f : 1.0f) * (1 + far);
            if (i >= count || (state & 0x2D) != 0x0C || (type & 0x1F) != 0x1F) continue; sprintf(want + strlen(want), "%d ", i); if (!(g_pass >> i & 1)) continue;
            if (best < 0) best = i; else { float a = 0, b = 0; for (int k = 0; k < 3; ++k) { a += (g_pos[i][k] - compare[k]) * (g_pos[i][k] - compare[k]); b += (g_pos[best][k] - compare[k]) * (g_pos[best][k] - compare[k]); } if (a <= b) best = i; }
        }
        void* result[2] = { &head, &head }; CHECK((Dirty(), Function(&g_tools, 0, &g_filter, compare, result)) == (best >= 0)); EXPECT(want); CHECK(result[0] == (best < 0 ? 0 : g_thing[best]) && result[1] == &head);
    }
    CHECK(Here() == level);
    printf(g_fails ? "0065f744_TEST FAIL\n" : "0065f744_TEST PASS\n");
    return g_fails ? 1 : 0;
}
