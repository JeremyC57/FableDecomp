// Behaviour test for 0x00C27EA0: the area header is written at the address and linked between its neighbours; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_CreateArea_00c27ea0.cpp"


int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader area[3]; std::memset(area, 0x5a, sizeof area);
    area[0].NextContiguous = 0; area[2].PrevContiguous = 0;
    CHeader* made = pool->CreateArea(&area[1], 512, &area[0], &area[2]);
    if (made != &area[1] || made->Size != 480 || made->Padding != 0 || made->Status != 'N' || made->Locked != 0 || made->Resource != 0) ok = 0;
    if (made->PrevContiguous != &area[0] || made->NextContiguous != &area[2] || area[0].NextContiguous != made || area[2].PrevContiguous != made) ok = 0;
    if (made->Handle != 0x5a5a5a5a) ok = 0;                 // the handle word is not written
    made = pool->CreateArea(&area[1], 64, 0, 0);
    if (made->Size != 32 || made->PrevContiguous || made->NextContiguous) ok = 0;
    std::printf(ok ? "00c27ea0_TEST PASS\n" : "00c27ea0_TEST FAIL\n");
    return ok ? 0 : 1;
}
