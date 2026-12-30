// Behaviour test for 0x00518850: CThingSearchTools::GetAllThings(filter, result) const -- the things that are in the scans and pass all three filters go behind the result
// Every state byte, every answer of the filters, results with and without room.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(const void* self, void*, void* const* filter, long** result);
#pragma comment(linker, "/alternatename:@Function@16=??$GetAllThings@VCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z")
struct Node { Node *next, *prev; unsigned char* thing; }; static unsigned char g_thing[3][0xA0]; static long g_tools, g_filter[3]; static Node* g_list; static int g_pass[3];
extern "C" void* __fastcall Classes(const void* self) { CHECK(self == &g_tools); return &g_list; }
static bool Ask(int which, const void* self, const void* thing) { int i = ((const unsigned char*)thing - g_thing[0]) / 0xA0; char text[8]; CHECK(self == &g_filter[which]); sprintf(text, "%d%c", i, 'a' + which); Log(text); return (g_pass[i] >> which & 1) != 0; }
extern "C" bool __fastcall Quest(const void* self, void*, const void* thing) { return Ask(0, self, thing); }
extern "C" bool __fastcall HasTC(const void* self, void*, const void* thing) { return Ask(1, self, thing); }
extern "C" bool __fastcall InArea(const void* self, void*, const void* thing) { return Ask(2, self, thing); }
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@Classes@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z=@Quest@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@HasTC@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_InArea@@QBE_NABVCThing@@@Z=@InArea@12")
int main()
{
    char* const level = Here();
    void* filter[3] = { &g_filter[0], &g_filter[1], &g_filter[2] }; Node head, node[3]; int i, round; g_list = &head;
    for (round = 0; round < 256 + 512; ++round) for (int room = 0; room < 3; ++room) {
        const int count = round < 256 ? 3 : (round >> 6) % 4; Node* last = &head; for (i = 0; i < count; ++i) { node[i].thing = g_thing[i]; last->next = &node[i]; node[i].prev = last; last = &node[i]; } last->next = &head; head.prev = last;
        char want[80]; long expected[4]; int n = 1; want[0] = 0; expected[0] = 7;
        for (i = 0; i < 3; ++i) { const int state = round < 256 ? (round + i * 85) & 255 : 0x8C | (i & 1) << 4; memset(g_thing[i], round & 1 ? 0xFF : 0, 0xA0); g_thing[i][0x91] = (unsigned char)state; g_pass[i] = round < 256 ? 7 : (round >> i) & 7; if (i >= count || (state & 0x2D) != 0x0C) continue;
            for (int f = 0; f < 3; ++f) { sprintf(want + strlen(want), "%d%c ", i, 'a' + f); if (!(g_pass[i] >> f & 1)) break; } if (g_pass[i] == 7) expected[n++] = (long)g_thing[i]; }
        long* result[4]; result[0] = (long*)malloc(4 * (1 + room)); result[0][0] = 7; result[1] = result[0] + 1; result[2] = result[0] + 1 + room; result[3] = (long*)0x5A5A5A5A; Dirty(); Function(&g_tools, 0, filter, result);
        EXPECT(want); CHECK(result[1] - result[0] == n && result[2] >= result[1] && result[3] == (long*)0x5A5A5A5A); for (i = 0; i < n; ++i) CHECK(result[0][i] == expected[i]); free(result[0]);
    }
    CHECK(Here() == level);
    printf(g_fails ? "00518850_TEST FAIL\n" : "00518850_TEST PASS\n");
    return g_fails ? 1 : 0;
}
