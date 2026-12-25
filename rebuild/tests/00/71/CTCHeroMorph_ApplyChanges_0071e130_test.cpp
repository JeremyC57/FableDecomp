// Behaviour test for 0x0071E130 CTCHeroMorph::DoMorphUpdate: runs the row's own function. Nothing happens unless Changed; otherwise the message goes to the parent thing and is destroyed,
// the texture morphs are rebuilt, the graphic appearance is flagged with 8 and Changed is cleared.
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
struct Probe { static void Run(void* morph) { ((CTCHeroMorph*)morph)->CTCHeroMorph::DoMorphUpdate(); } };
int main()
{
    static unsigned char thing[0x98], morph[0x64], appearance[16];
    *(void**)(thing + 0x64) = appearance; *(void**)(morph + 0x04) = thing;
    Probe::Run(morph);
    CHECK(g_order == 0);
    morph[0x3d] = 1;
    Probe::Run(morph);
    CHECK(g_constructed == 1 && g_sent == 2 && g_destroyed == 3 && g_updated == 4 && g_flagged == 5);
    CHECK(g_type == 3 && g_message == g_lastConstructed && g_lastDestroyed == g_lastConstructed && g_flags == 8 && morph[0x3d] == 0);
    std::printf(g_failed ? "0071e130_TEST FAIL\n" : "0071e130_TEST PASS\n");
    return g_failed;
}
