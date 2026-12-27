#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/CTCShotDefinitionBase_IsToDie_007bed10.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static long g_frame = 0;
long __fastcall CWorld::GetFrame() { return g_frame; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>();
    shot->DieOnFrame = 0;  g_frame = 100; CHECK(!shot->IsToDie());   // no frame set: never
    shot->DieOnFrame = -5; g_frame = 100; CHECK(!shot->IsToDie());
    shot->DieOnFrame = 10; g_frame = 20;  CHECK(shot->IsToDie());    // the frame is past
    shot->DieOnFrame = 10; g_frame = 10;  CHECK(!shot->IsToDie());   // on the frame itself: not yet
    shot->DieOnFrame = 10; g_frame = 5;   CHECK(!shot->IsToDie());
    if (g_fails) { std::printf("BEHAVIOR_FAIL\n"); return 1; }
    std::printf("007bed10_TEST PASS\n");
    return 0;
}
