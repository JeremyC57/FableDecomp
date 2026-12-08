// Behaviour test for vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Ufill @ 0x00C29840 on the genuine VS .NET 2003 <vector>: _Count
// copies of _Val are constructed at _Ptr through _Uninitialized_fill_n, and _Ptr + _Count comes back (reached through a derived class).
#include <cstdio>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

typedef PKCHandleBasedMemoryPool::CHandleInfo Handle;
Handle::CHandleInfo() : NextUnusedHandle(-1) { }

struct Probe : std::vector<Handle> {
    Handle* Fill(Handle* p, unsigned int n, const Handle& v) { return _Ufill(p, n, v); }
};

int main()
{
    Probe v;
    Handle buf[6];
    for (int i = 0; i < 6; ++i) buf[i].NextUnusedHandle = 100 + i;
    Handle x; x.NextUnusedHandle = 7;
    bool ok = v.Fill(buf, 0u, x) == buf && buf[0].NextUnusedHandle == 100;
    Handle* r = v.Fill(buf + 1, 4u, x);
    ok = ok && r == buf + 5 && buf[0].NextUnusedHandle == 100 && buf[5].NextUnusedHandle == 105;
    for (int k = 1; k <= 4; ++k) if (buf[k].NextUnusedHandle != 7) ok = false;
    if (!ok) { std::printf("00c29840_TEST FAIL\n"); return 1; }
    std::printf("00c29840_TEST PASS\n");
    return 0;
}
