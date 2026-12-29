// SetReverbParameters (the parent of the unwind funclet 0x012115BA): under the module lock the 21 parameters go to +0x82C, the mark at +0x828 is set, then the fader at +0x7D8 starts to fade out.
#include "../src/compiled/01/21/global_Unwind012115ba_012115ba.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("012115ba_TEST FAIL: %s\n", #x); return 1; }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_soundSystemLock;
static int held, locks, calls, wrong; static CFader* fader; static double room[sizeof(CSoundEventManager) / 8 + 1]; static LHA::CReverbParameters in;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; ++locks; if (s != &g_soundSystemLock) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
void CFader::FadeOut()
{
    ++calls; fader = this;
    if (held != 1 || reinterpret_cast<char*>(room)[0x828] != 1 || std::memcmp(reinterpret_cast<char*>(room) + 0x82c, &in, 84)) ++wrong;
}
int main()
{
    char* p = reinterpret_cast<char*>(room); int i;
    for (i = 0; i < 21; ++i) in.Parameters[i] = 0.5f * (i + 1);
    std::memset(room, 0x55, sizeof(room));
    bool result = reinterpret_cast<CSoundEventManager*>(room)->CSoundEventManager::SetReverbParameters(in);
    CHECK(result && locks == 1 && held == 0 && calls == 1 && wrong == 0 && reinterpret_cast<char*>(fader) == p + 0x7d8);
    for (i = 0; i < 0x890; ++i) if (i != 0x828 && (i < 0x82c || i >= 0x880)) CHECK(p[i] == 0x55);
    for (i = 0; i < 21; ++i) CHECK(in.Parameters[i] == 0.5f * (i + 1));
    std::printf("012115ba_TEST PASS\n");
    return 0;
}
