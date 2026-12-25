// Behaviour test for 0x0071B800 NTCMessages::CMessageOnMorphChanged::CMessageOnMorphChanged: runs the row's own function: base constructor, then the class table.
#include <cstdio>
#include <new>
#include "engine/CBaseClass.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_order = 0, g_constructed = 0, g_destroyed = 0; static void* g_lastConstructed = 0; static void* g_lastDestroyed = 0;
CBaseClass::CBaseClass() { g_constructed = ++g_order; g_lastConstructed = this; }
CBaseClass::~CBaseClass() { g_destroyed = ++g_order; g_lastDestroyed = this; }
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
int main()
{
    NTCMessages::CMessageOnMorphChanged* m = new NTCMessages::CMessageOnMorphChanged;
    CHECK(g_constructed == 1 && g_lastConstructed == m && g_destroyed == 0);
    CHECK(((NTCMessages::CMessageBase*)m)->GetType() == 3);
    std::printf(g_failed ? "0071b800_TEST FAIL\n" : "0071b800_TEST PASS\n");
    return g_failed;
}
