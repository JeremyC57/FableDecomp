// SetReverbFadeDownTimeMS: under the module lock, the fader at +0x7D8 gets the time through SetFadeOutTime.
#include "../src/compiled/00/c1/unattributed_AddConstraintRepeat00c117f0_00c117f0.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c117f0_TEST FAIL: %s\n", #x); return 1; }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_soundSystemLock;
static int held, calls, wrong; static float time; static CFader* fader;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; if (s != &g_soundSystemLock) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
void CFader::SetFadeOutTime(float t) { ++calls; time = t; fader = this; if (held != 1) ++wrong; }
int main()
{
    static double room[sizeof(CSoundEventManager) / 8 + 1];
    CSoundEventManager* m = reinterpret_cast<CSoundEventManager*>(room);
    m->CSoundEventManager::SetReverbFadeDownTimeMS(125.0f);
    CHECK(calls == 1 && time == 125.0f && held == 0 && wrong == 0);
    CHECK(reinterpret_cast<char*>(fader) == reinterpret_cast<char*>(room) + 0x7d8);
    std::printf("00c117f0_TEST PASS\n");
    return 0;
}
