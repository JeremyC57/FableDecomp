// UpdatePlaybackReverbLevels: every playback with an event, in order, with the manager; the count is read again in each pass.
#include "../src/compiled/00/c1/CEntryOwner00c12000_ApplyEntries_00c12000.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c12000_TEST FAIL: %s\n", #x); return 1; }
static double room[sizeof(CSoundEventManager) / 8 + 1], slots[4][8];
static CSoundEventManager* const manager = reinterpret_cast<CSoundEventManager*>(room);
static CCodaPlayback* Slot(int i) { return reinterpret_cast<CCodaPlayback*>(slots[i]); }
static int calls, order[4], wrong, shrink = -1;
template <> CCodaPlayback* PKCFrallocStatic<CCodaPlayback>::Get(unsigned long i) { if (this != &manager->m_events.Playbacks || i > 3) ++wrong; return Slot(i); }
void CCodaPlayback::UpdateReverbLevel(CSoundEventManager* m)
{
    if (m != manager) ++wrong;
    for (int i = 0; i < 4; ++i) if (this == Slot(i)) order[calls++] = i;
    if (calls == shrink) manager->m_events.Playbacks.m_count = 1;
}
int main()
{
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(&calls);
    CHECK(reinterpret_cast<char*>(&manager->m_events.Playbacks) == reinterpret_cast<char*>(room) + 0x224);
    manager->UpdatePlaybackReverbLevels(); CHECK(calls == 0 && wrong == 0);
    manager->m_events.Playbacks.m_count = 4; Slot(0)->PEvent = event; Slot(2)->PEvent = event; Slot(3)->PEvent = event;
    manager->UpdatePlaybackReverbLevels(); CHECK(calls == 3 && order[0] == 0 && order[1] == 2 && order[2] == 3 && wrong == 0);
    calls = 0; shrink = 1; manager->UpdatePlaybackReverbLevels(); CHECK(calls == 1 && wrong == 0);
    std::printf("00c12000_TEST PASS\n");
    return 0;
}
