// Behaviour test for 0x0071EE50 NTCMessages::CMessageOnMorphChanged::`scalar deleting destructor': runs the row's own function: the base destructor, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <new>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_constructed = 0, g_destroyed = 0; static void* g_lastConstructed = 0; static void* g_lastDestroyed = 0;
CBaseClass::CBaseClass() { g_constructed = ++g_order; g_lastConstructed = this; }
static int g_dtors = 0;
CBaseClass::~CBaseClass() { ++g_dtors; g_destroyed = ++g_order; g_lastDestroyed = this; }
namespace NTCMessages {                                   // declared only: constructors and class tables come from the row's object
class CMessageBase : public CBaseClass { public: CMessageBase(); virtual unsigned long GetType() const; };
class CMessageOnMorphChanged : public CMessageBase { public: CMessageOnMorphChanged(); virtual unsigned long GetType() const; };
unsigned long CMessageBase::GetType() const { return 77; }
unsigned long CMessageOnMorphChanged::GetType() const { return 3; }
}
static int g_sent = 0, g_updated = 0, g_flagged = 0; static unsigned long g_type = 0, g_flags = 0; static const void* g_message = 0;
class CThing { public: void SendMessageW(const NTCMessages::CMessageBase& message); };
void CThing::SendMessageW(const NTCMessages::CMessageBase& message) { g_sent = ++g_order; g_type = message.GetType(); g_message = &message; }
namespace NGraphicAppearance { struct CTCGraphicAppearance { void SetAsChanged(unsigned long flags); }; }
void NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(unsigned long flags) { g_flagged = ++g_order; g_flags = flags; }
class CTCHeroMorph { protected: virtual void DoMorphUpdate(); private: void UpdateTextureMorphs(); friend struct Probe; };
void CTCHeroMorph::UpdateTextureMorphs() { g_updated = ++g_order; }
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
int main()
{
    void* object = new NTCMessages::CMessageOnMorphChanged;
    void* table = *(void**)object;                                   // the base destructor stores its own table: put this one back before each run
    CHECK(RunSlot0(object, 0) == object && g_dtors == 1 && g_freed == 0);
    *(void**)object = table;
    CHECK(RunSlot0(object, 1) == object && g_dtors == 2 && g_freed == 1 && g_lastFreed == object);
    *(void**)object = table;
    CHECK(RunSlot0(object, 2) == object && g_dtors == 3 && g_freed == 1);
    CHECK(g_lastDestroyed == object);
    std::printf(g_failed ? "0071ee50_TEST FAIL\n" : "CLandscapeBackgroundPatch_0071ee50_TEST PASS\n");
    return g_failed;
}
