// UpdateReverbLevel hands the same object and the manager on, once.
#include "../src/compiled/00/c2/ConsvalstdallocatorstdpairEHeroMorphTypeCParticleMorphsCEntrystdpairEHeroMorphTy_CEntryconst_00c27540.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c27540_TEST FAIL: %s\n", #x); return 1; }
static int calls; static void* object; static CSoundEventManager* seen;
void CPhysicalPlayer::UpdateManagerTime(CSoundEventManager* manager) { ++calls; object = this; seen = manager; }
int main()
{
    static double room[8]; int m = 0;
    CSoundEventManager* manager = reinterpret_cast<CSoundEventManager*>(&m);
    reinterpret_cast<CCodaPlayback*>(room)->UpdateReverbLevel(manager);
    CHECK(calls == 1 && object == room && seen == manager);
    std::printf("PASS_00c27540\n");
    return 0;
}
