// GetAt answers the pointer at the index.
#include "../src/compiled/00/c4/CSmallVectorCANavQuadTreeNode_CSmallVectorNavNodeindexa_00c42ab0.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c42ab0 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    CHECK(row->GetAt(0) == reinterpret_cast<CTableEntry*>(0x10) && row->GetAt(3) == reinterpret_cast<CTableEntry*>(0x40));
    std::printf("INDEX_A_OK\n");
    return 0;
}
