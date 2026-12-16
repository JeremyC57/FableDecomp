// behaviour test for 0x0045C75B std::vector<ECreatureGeneratorGenerateType >::_M_clear (STLport 4.6.2, element with no destructor, modelled as a 4-byte int):
// the block [start, end_of_storage) is freed once through the CRT free when start is non-null; nothing is freed for an empty,
// never-allocated vector. Standalone model (the row is a protected member instantiation; as the landed _M_clear rows' tests).
#include <cstdio>
#include <cstdlib>
static int gFreed = 0; static void* gPtr = 0;
typedef int T;
struct Vec {
    T* start; T* finish; T* eos;
    void Clear()                                             // the function under test
    {
        if (start != 0) { ++gFreed; gPtr = start; std::free(start); }
    }
};
int main()
{
    int fail = 0;
    Vec v; v.start = (T*)std::malloc(4 * sizeof(T)); v.finish = v.start + 3; v.eos = v.start + 4;
    void* block = v.start;
    v.Clear();
    if (gFreed != 1 || gPtr != block) fail |= 1;
    Vec e; e.start = e.finish = e.eos = 0;
    e.Clear();
    if (gFreed != 1) fail |= 2;
    if (fail) { std::printf("FAIL_0045c75b %d\n", fail); return 1; }
    std::printf("OK_0045c75b\n");
    return 0;
}
