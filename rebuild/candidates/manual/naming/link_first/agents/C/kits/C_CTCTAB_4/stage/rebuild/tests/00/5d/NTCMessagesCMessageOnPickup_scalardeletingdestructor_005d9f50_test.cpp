// Behaviour test for 0x005D9F50 NTCMessages::CMessageOnPickup::`scalar deleting destructor': runs the row's own function: the base destructor, then operator delete when bit 0 of the flags is set.
// The function that makes the message sends it to the thing; its class table is read there.
#include <cstdio>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_made = 0, g_gone = 0;
CBaseClass::CBaseClass() { ++g_made; }
static void* g_lastGone = 0;
CBaseClass::~CBaseClass() { ++g_gone; g_lastGone = this; }
namespace NTCMessages {
class CMessageBase : public CBaseClass { public: virtual unsigned long GetType() const; };
class CMessageOnPickup : public CMessageBase { public: virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageOnPickup::GetType() const { return 5; }
}
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
static void* g_table = 0; static unsigned long g_type = 0;
class CThing { public: void SendMessageW(const NTCMessages::CMessageBase& message); void SetAsGameStatePersisted(bool persisted); void Kill(bool flag); };
void CThing::SendMessageW(const NTCMessages::CMessageBase& message) { g_table = *(void**)&message; g_type = message.GetType(); }
void CThing::SetAsGameStatePersisted(bool) { }
void CThing::Kill(bool) { }
static bool __fastcall AddItem(void*, int, void*, int, int, long, int) { return false; }
namespace NInventory { class CTCInventoryBase; }
class CTCInventoryItem { public: bool AddToInventory(NInventory::CTCInventoryBase& inventory, bool a, bool b, long c, bool d, bool levelPersistent); };
int main()
{
    static unsigned char thing[0x98]; static void* item[10]; static void* slots[96]; slots[80] = (void*)AddItem; void* inventory[1] = { slots }; item[1] = thing;
    CHECK(!((CTCInventoryItem*)item)->AddToInventory(*(NInventory::CTCInventoryBase*)inventory, false, false, 0, false, false));
    CHECK(g_table != 0 && g_type == 5 && g_gone == 1);
    g_gone = 0; static void* storage[2]; storage[0] = g_table; void* object = storage;
    void* table = *(void**)object;                                   // the base destructor stores its own table: put this one back before each run
    CHECK(RunSlot0(object, 0) == object && g_gone == 1 && g_freed == 0);
    *(void**)object = table;
    CHECK(RunSlot0(object, 1) == object && g_gone == 2 && g_freed == 1 && g_lastFreed == object);
    *(void**)object = table;
    CHECK(RunSlot0(object, 2) == object && g_gone == 3 && g_freed == 1);
    CHECK(g_lastGone == object);
    std::printf(g_failed ? "005d9f50_TEST FAIL\n" : "PASS_005d9f50\n");
    return g_failed;
}
