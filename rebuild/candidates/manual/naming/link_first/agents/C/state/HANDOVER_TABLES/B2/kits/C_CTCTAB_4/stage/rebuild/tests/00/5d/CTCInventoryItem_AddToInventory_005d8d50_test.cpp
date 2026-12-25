// Behaviour test for 0x005D8D50 CTCInventoryItem::AddToInventory: runs the row's own function: pickup message, the inventory asked, the flags of the thing set by the result, then the thing killed.
#include <cstdio>
#include <cstring>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_made = 0, g_gone = 0;
CBaseClass::CBaseClass() { ++g_made; }
CBaseClass::~CBaseClass() { ++g_gone; }
namespace NTCMessages {
class CMessageBase : public CBaseClass { public: virtual unsigned long GetType() const; };
class CMessageOnPickup : public CMessageBase { public: virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageOnPickup::GetType() const { return 5; }
}
static int g_sent = 0, g_persisted = 0, g_kills = 0, g_persistedValue = -1, g_killValue = -1; static unsigned long g_type = 0; static void* g_thingSelf = 0;
class CThing { public: void SendMessageW(const NTCMessages::CMessageBase& message); void SetAsGameStatePersisted(bool persisted); void Kill(bool flag); };
void CThing::SendMessageW(const NTCMessages::CMessageBase& message) { ++g_sent; g_type = message.GetType(); g_thingSelf = this; }
void CThing::SetAsGameStatePersisted(bool persisted) { ++g_persisted; g_persistedValue = persisted; }
void CThing::Kill(bool flag) { ++g_kills; g_killValue = flag; }
static int g_asked = 0; static bool g_accept = true; static void* g_askedThing = 0; static int g_a, g_b, g_d; static long g_c;
static bool __fastcall AddItem(void*, int, void* thing, int a, int b, long c, int d)
{ ++g_asked; g_askedThing = thing; g_a = a & 0xff; g_b = b & 0xff; g_c = c; g_d = d & 0xff; CHECK(g_sent == g_asked && g_gone == g_asked); return g_accept; }
namespace NInventory { class CTCInventoryBase; }
class CTCInventoryItem { public: bool AddToInventory(NInventory::CTCInventoryBase& inventory, bool a, bool b, long c, bool d, bool levelPersistent); };
int main()
{
    static unsigned char thing[0x98]; static void* item[10]; static void* table[96]; table[80] = (void*)AddItem; void* inventoryObject[1] = { table };
    NInventory::CTCInventoryBase& inventory = *(NInventory::CTCInventoryBase*)inventoryObject; CTCInventoryItem* self = (CTCInventoryItem*)item; item[1] = thing;
    CHECK(self->AddToInventory(inventory, true, false, 77, true, true));                    // accepted, level persistent
    CHECK(item[4] == inventoryObject && g_sent == 1 && g_type == 5 && g_thingSelf == thing && g_asked == 1 && g_askedThing == thing && g_a == 1 && g_b == 0 && g_c == 77 && g_d == 1);
    CHECK(thing[0x92] == 0x10 && thing[0x93] == 0x02 && g_persisted == 1 && g_persistedValue == 1 && g_kills == 1 && g_killValue == 0);
    thing[0x92] = 0xff; thing[0x93] = 0; item[4] = 0;
    CHECK(self->AddToInventory(inventory, false, true, -5, false, false));                  // accepted, not level persistent
    CHECK(item[4] == inventoryObject && thing[0x92] == 0xef && thing[0x93] == 0 && g_persisted == 2 && g_persistedValue == 0 && g_kills == 2 && g_a == 0 && g_b == 1 && g_c == -5 && g_d == 0);
    thing[0x92] = 0x10; item[4] = 0; g_accept = false;
    CHECK(!self->AddToInventory(inventory, true, true, 1, true, true));                     // refused: only the message and the kill
    CHECK(item[4] == 0 && thing[0x92] == 0x10 && thing[0x93] == 0 && g_persisted == 2 && g_kills == 3 && g_sent == 3);
    std::printf(g_failed ? "005d8d50_TEST FAIL\n" : "005d8d50_TEST PASS\n");
    return g_failed;
}
