// Behaviour test for 0x005D8C90 NTCMessages::CMessageOnPickup::CMessageOnPickup: runs the row's own function: the base constructor on the same object, then the class table; nothing else is written.
#include <cstdio>
#include <new>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_made = 0, g_gone = 0;
static void* g_lastMade = 0;
CBaseClass::CBaseClass() { ++g_made; g_lastMade = this; }
CBaseClass::~CBaseClass() { ++g_gone; }
namespace NTCMessages {
class CMessageBase : public CBaseClass { public: CMessageBase(); virtual unsigned long GetType() const; };
class CMessageOnPickup : public CMessageBase { public: CMessageOnPickup(); virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageOnPickup::GetType() const { return 5; }
}
class CThing { public: void SendMessageW(const NTCMessages::CMessageBase& message); void SetAsGameStatePersisted(bool persisted); void Kill(bool flag); };
void CThing::SendMessageW(const NTCMessages::CMessageBase&) { }
void CThing::SetAsGameStatePersisted(bool) { }
void CThing::Kill(bool) { }
int main()
{
    static void* storage[3]; storage[0] = storage; storage[1] = storage + 1; storage[2] = storage + 2;
    NTCMessages::CMessageBase* made = new (&storage[0]) NTCMessages::CMessageOnPickup;
    CHECK((void*)made == (void*)storage && g_made == 1 && g_lastMade == (void*)storage && g_gone == 0);
    CHECK(made->GetType() == 5);                                 // through the class table of the row's object
    CHECK(storage[1] == (void*)(storage + 1) && storage[2] == (void*)(storage + 2));
    std::printf(g_failed ? "005d8c90_TEST FAIL\n" : "005d8c90_TEST PASS\n");
    return g_failed;
}
