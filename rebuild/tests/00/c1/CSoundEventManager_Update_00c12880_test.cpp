// Update: under the module lock, every active event with the flags, then the flags are cleared, pending items, reverb and audio resources, in this order.
#include "../src/compiled/00/c1/CSoundEventManager_Update_00c12880.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c12880_TEST FAIL: %s\n", #x); return 1; }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_soundSystemLock;
static CSoundEventManager* manager; static CSoundEvent* events; static CAudioResources* resources;
static char steps[16]; static int n, held, wrong; static unsigned long flags;
static void Step(char c) { steps[n++] = c; steps[n] = 0; if (held != 1) ++wrong; }
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { ++held; if (s != &g_soundSystemLock) ++wrong; }
PKCProtectionInstance::~PKCProtectionInstance() { --held; }
CSoundEvent* CSoundEventPool::Get(unsigned long i) { if (this != &manager->m_events) ++wrong; return events + i; }
long CSoundEvent::IsActive() { return this != events + 1; }
void CSoundEvent::Update(CSoundEventManager* m, unsigned long f) { if (m != manager) ++wrong; flags = f; Step(static_cast<char>('0' + (this - events))); }
void CSoundEventManager::AssignPendingItems() { if (m_flags != 0) ++wrong; Step('a'); }
void CSoundEventManager::UpdateReverb() { if (this != manager) ++wrong; Step('r'); }
void CAudioResources::Update() { if (this != resources) ++wrong; Step('s'); }
int main()
{
    static double room[sizeof(CSoundEventManager) / 8 + 1], three[3], other[4];
    manager = reinterpret_cast<CSoundEventManager*>(room); events = reinterpret_cast<CSoundEvent*>(three); resources = reinterpret_cast<CAudioResources*>(other);
    manager->Resources = resources; manager->m_events.m_count = 3; manager->m_flags = 6;
    manager->Update();
    CHECK(std::strcmp(steps, "02ars") == 0 && flags == 6 && manager->m_flags == 0 && held == 0 && wrong == 0);
    std::printf("00c12880_TEST PASS\n");
    return 0;
}
