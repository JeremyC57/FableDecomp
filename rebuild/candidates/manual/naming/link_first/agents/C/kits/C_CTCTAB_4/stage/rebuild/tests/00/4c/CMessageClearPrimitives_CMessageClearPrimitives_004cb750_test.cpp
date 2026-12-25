// Behaviour test for 0x004CB750 NTCMessages::CMessageClearPrimitives::CMessageClearPrimitives: runs the row's own function: the base constructor on the same object, then the class table; nothing else is written.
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
class CMessageClearPrimitives : public CMessageBase { public: CMessageClearPrimitives(); virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageClearPrimitives::GetType() const { return 5; }
}
class CThing { protected: void UpdateThingScanInclusion(); public: void SendMessageW(const NTCMessages::CMessageBase& message); };
void CThing::UpdateThingScanInclusion() { }
void CThing::SendMessageW(const NTCMessages::CMessageBase&) { }
int main()
{
    static void* storage[3]; storage[0] = storage; storage[1] = storage + 1; storage[2] = storage + 2;
    NTCMessages::CMessageBase* made = new (&storage[0]) NTCMessages::CMessageClearPrimitives;
    CHECK((void*)made == (void*)storage && g_made == 1 && g_lastMade == (void*)storage && g_gone == 0);
    CHECK(made->GetType() == 5);                                 // through the class table of the row's object
    CHECK(storage[1] == (void*)(storage + 1) && storage[2] == (void*)(storage + 2));
    std::printf(g_failed ? "004cb750_TEST FAIL\n" : "004cb750_TEST PASS\n");
    return g_failed;
}
