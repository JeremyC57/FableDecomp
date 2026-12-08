// Behaviour test for vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Xlen @ 0x00C28DC0 on the genuine VS .NET 2003 <vector>: the
// protected thrower raises a std::length_error carrying "vector<T> too long" and never returns (reached through a derived class).
#include <cstdio>
#include <cstring>
#include <stdexcept>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::CHandleInfo::CHandleInfo() : NextUnusedHandle(-1) { }

struct Probe : std::vector<PKCHandleBasedMemoryPool::CHandleInfo> {
    int m_reached;
    void Raise() { _Xlen(); m_reached = 1; }
};

int main()
{
    Probe p;
    p.m_reached = 0;
    int caught = 0;
    try { p.Raise(); }
    catch (const std::length_error& e) { caught = std::strcmp(e.what(), "vector<T> too long") == 0 ? 1 : 2; }
    catch (...) { caught = 3; }
    if (caught != 1 || p.m_reached != 0) { std::printf("00c28dc0_TEST FAIL (%d)\n", caught); return 1; }
    std::printf("00c28dc0_TEST PASS\n");
    return 0;
}
