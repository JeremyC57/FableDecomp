#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/NThingShotCTCShotDefinitionNymphFun_UpdateMovement_007bbb35.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    // The function is empty: it returns and leaves the object as it is.
    NThingShot::CTCShotDefinitionNymphFun* shot = Raw<NThingShot::CTCShotDefinitionNymphFun>();
    std::memset(shot, 0x5A, sizeof(*shot));
    shot->NThingShot::CTCShotDefinitionNymphFun::UpdateMovement();
    for (unsigned int i = 0; i < sizeof(*shot); ++i) CHECK(reinterpret_cast<unsigned char*>(shot)[i] == 0x5A);
    if (g_fails) { std::printf("FAIL_007bbb35\n"); return 1; }
    std::printf("PASS_007bbb35\n");
    return 0;
}
