// Test for CSoundBankLH::Close (0x00A0B6C0): the library bank object is deleted (its slot 0) and the pointer cleared; without a bank nothing is called.
// The row shares its object with ~CSoundBankLH (0x00A0B9A0), so the other slots of the table and the base destructor are defined here.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseClass::~CBaseClass() { }
class CASoundBankSoundData { };
void CSoundBankLH::Open(const CWideString&) { }
void CSoundBankLH::SetBinaryLocation(const CWideString&) { }
CCountedPointer<const CASoundBankSoundData> CSoundBankLH::GetSoundData(long, bool) const { return CCountedPointer<const CASoundBankSoundData>(); }
bool CSoundBankLH::IsSoundDataLoaded(long, bool) const { return false; }
float CSoundBankLH::GetSoundDuration(long) const { return 0.0f; }
void CSoundBankLH::SetAtmosVolume(float) { }
void CSoundBankLH::SetAsAtmosBank() { }
bool CSoundBankLH::IsCriteriaRegistered(const CCharString&) const { return false; }
bool CSoundBankLH::IsAtmosBank() const { return false; }
unsigned int CSoundBankLH::GetAudioDriverCount() const { return 0; }

static int g_called = 0;
static void* g_called_on = 0;
struct TestBank { virtual void DeleteMe() { g_called++; g_called_on = this; } };

int main()
{
    TestBank bank;
    void* raw[8];
    std::memset(raw, 0, sizeof(raw));
    raw[4] = &bank;                                     // +0x10 BackendBank
    CSoundBankLH* p = reinterpret_cast<CSoundBankLH*>(raw);
    p->CSoundBankLH::Close();
    bool ok1 = g_called == 1 && g_called_on == &bank && raw[4] == 0;
    p->CSoundBankLH::Close();
    bool ok2 = g_called == 1 && raw[4] == 0;
    std::printf(ok1 && ok2 ? "00a0b6c0_TEST PASS\n" : "00a0b6c0_TEST FAIL\n");
    return 0;
}
