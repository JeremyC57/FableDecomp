// Behaviour test for 0x00C27F50: the area leaves its free list and its list links are cleared; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_RemoveFreeArea_00c27f50.cpp"


int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader a, b; std::memset(&a, 0, sizeof a); std::memset(&b, 0, sizeof b);
    CHeader* head = &a;
    a.Status = 'N'; a.RefAvailable = &head; a.NextAvailable = &b; b.Status = 'N'; b.RefAvailable = &a.NextAvailable;
    pool->RemoveFreeArea(&a);
    if (head != &b || b.RefAvailable != &head || a.Status != 0 || a.RefAvailable || a.NextAvailable || b.Status != 'N') ok = 0;
    pool->RemoveFreeArea(&b);                               // the last one
    if (head != 0 || b.Status != 0 || b.RefAvailable) ok = 0;
    CHeader x, y, z; std::memset(&x, 0, sizeof x); y = z = x; CHeader* list = &x;      // the middle one of three, then the first, then the last
    x.RefAvailable = &list; x.NextAvailable = &y; y.RefAvailable = &x.NextAvailable; y.NextAvailable = &z; z.RefAvailable = &y.NextAvailable; x.Status = y.Status = z.Status = 'N';
    pool->RemoveFreeArea(&y);
    if (x.NextAvailable != &z || z.RefAvailable != &x.NextAvailable || y.RefAvailable || y.NextAvailable || y.Status != 0) ok = 0;
    pool->RemoveFreeArea(&x);
    if (list != &z || z.RefAvailable != &list || x.Status != 0) ok = 0;
    pool->RemoveFreeArea(&z);
    if (list != 0 || z.Status != 0 || z.RefAvailable) ok = 0;
    std::printf(ok ? "00c27f50_TEST PASS\n" : "00c27f50_TEST FAIL\n");
    return ok ? 0 : 1;
}
