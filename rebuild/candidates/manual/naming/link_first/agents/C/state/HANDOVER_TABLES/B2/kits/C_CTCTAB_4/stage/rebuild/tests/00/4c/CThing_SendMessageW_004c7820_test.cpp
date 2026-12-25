// Behaviour test for 0x004C7820 CThing::SendMessageW: runs the row's own function: the message reaches each live component with adding forbidden, then adding is permitted again.
#include <cstdio>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
// Components as the function sees them: class table, parent, ToBeRemoved; the list holds {type, component} pairs
struct SComponent { void** table; void* parent; unsigned char toBeRemoved; };
static unsigned char g_thing[0x98]; static struct { long type; SComponent* component; } g_list[3]; static SComponent g_tc[3];
static void MakeThing(void** table)
{
    for (int i = 0; i < 3; ++i) { g_tc[i].table = table; g_tc[i].parent = g_thing; g_tc[i].toBeRemoved = i == 1; g_list[i].type = i + 1; g_list[i].component = &g_tc[i]; }
    *(void**)(g_thing + 0x44) = g_list; *(void**)(g_thing + 0x48) = g_list + 3;
}
static int g_calls = 0, g_permitted = 0; static void* g_called[4]; static const void* g_message = 0;
static void __fastcall Handle(void* self, int, const void* message) { g_called[g_calls++] = self; g_message = message; g_permitted += (g_thing[0x93] & 0x40) != 0; }
namespace NTCMessages { class CMessageBase; }
class CThing { public: void SendMessageW(const NTCMessages::CMessageBase& message); };
int main()
{
    static void* table[28]; table[27] = (void*)Handle; MakeThing(table); long message = 0;
    g_thing[0x93] = 0xd5;
    ((CThing*)g_thing)->SendMessageW(*(const NTCMessages::CMessageBase*)&message);
    CHECK(g_calls == 2 && g_called[0] == &g_tc[0] && g_called[1] == &g_tc[2] && g_message == &message && g_permitted == 0);
    CHECK(g_thing[0x93] == 0xd5);
    g_thing[0x93] = 0x15; *(void**)(g_thing + 0x48) = g_list;       // no components: adding is permitted afterwards all the same
    ((CThing*)g_thing)->SendMessageW(*(const NTCMessages::CMessageBase*)&message);
    CHECK(g_calls == 2 && g_thing[0x93] == 0x55);
    std::printf(g_failed ? "004c7820_TEST FAIL\n" : "004c7820_TEST PASS\n");
    return g_failed;
}
