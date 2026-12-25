// Behaviour test for 0x004C8CF0 CThing::SetInLimbo: runs the row's own function. The same state does nothing; a change stores the bit, refreshes the scan inclusion, tells each live component
// with adding forbidden, runs the thing's own hook and sends one clear-primitives message.
#include <cstdio>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_made = 0, g_gone = 0;
CBaseClass::CBaseClass() { ++g_made; }
CBaseClass::~CBaseClass() { ++g_gone; }
namespace NTCMessages {
class CMessageBase : public CBaseClass { public: virtual unsigned long GetType() const; };
class CMessageClearPrimitives : public CMessageBase { public: virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageClearPrimitives::GetType() const { return 5; }
}
// Components as the function sees them: class table, parent, ToBeRemoved; the list holds {type, component} pairs
struct SComponent { void** table; void* parent; unsigned char toBeRemoved; };
static unsigned char g_thing[0x98]; static struct { long type; SComponent* component; } g_list[3]; static SComponent g_tc[3];
static void MakeThing(void** table)
{
    for (int i = 0; i < 3; ++i) { g_tc[i].table = table; g_tc[i].parent = g_thing; g_tc[i].toBeRemoved = i == 1; g_list[i].type = i + 1; g_list[i].component = &g_tc[i]; }
    *(void**)(g_thing + 0x44) = g_list; *(void**)(g_thing + 0x48) = g_list + 3;
}
static int g_told = 0, g_permitted = 0, g_hooks = 0, g_scans = 0, g_sent = 0, g_toldLimbo = 0, g_hookLimbo = 0, g_hookOrder = 0, g_sentOrder = 0; static unsigned long g_type = 0;
static void __fastcall ComponentLimbo(void*, int, int inLimbo) { ++g_told; ++g_order; g_toldLimbo = inLimbo & 0xff; g_permitted += (g_thing[0x93] & 0x40) != 0; }
static void __fastcall ThingLimbo(void* self, int, int inLimbo) { if (self == g_thing) ++g_hooks; g_hookOrder = ++g_order; g_hookLimbo = inLimbo & 0xff; CHECK((g_thing[0x93] & 0x40) != 0); }
class CThing { protected: void UpdateThingScanInclusion(); public: void SendMessageW(const NTCMessages::CMessageBase& message); void SetInLimbo(bool inLimbo); };
void CThing::UpdateThingScanInclusion() { ++g_scans; CHECK(g_told == (g_scans - 1) * 2); }
void CThing::SendMessageW(const NTCMessages::CMessageBase& message) { ++g_sent; g_sentOrder = ++g_order; g_type = message.GetType(); }
int main()
{
    static void* components[28]; components[16] = (void*)ComponentLimbo; MakeThing(components);
    static void* things[64]; things[14] = (void*)ThingLimbo; *(void**)g_thing = things;
    g_thing[0x91] = 0x5e; g_thing[0x93] = 0x15; CThing* thing = (CThing*)g_thing;
    thing->SetInLimbo(false);
    CHECK(g_scans == 0 && g_told == 0 && g_hooks == 0 && g_sent == 0 && g_thing[0x91] == 0x5e && g_thing[0x93] == 0x15);
    thing->SetInLimbo(true);
    CHECK(g_thing[0x91] == 0x7e && g_thing[0x93] == 0x55 && g_scans == 1 && g_told == 2 && g_toldLimbo == 1 && g_permitted == 0);
    CHECK(g_hooks == 1 && g_hookLimbo == 1 && g_sent == 1 && g_type == 5 && g_hookOrder == 3 && g_sentOrder == 4 && g_made == 1 && g_gone == 1);
    thing->SetInLimbo(false);
    CHECK(g_thing[0x91] == 0x5e && g_scans == 2 && g_told == 4 && g_toldLimbo == 0 && g_permitted == 0 && g_hooks == 2 && g_hookLimbo == 0 && g_sent == 2);
    std::printf(g_failed ? "004c8cf0_TEST FAIL\n" : "004c8cf0_TEST PASS\n");
    return g_failed;
}
