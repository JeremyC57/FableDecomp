// CItem::GetName answers the shared empty string itself, not a copy, and leaves the item alone.
#include "../src/compiled/00/c1/gapscan_sub00c1ec60_00c1ec60.cpp"
#include "engine/CString.h"
#include <cstdio>
#include <new>
CString g_EmptyCString;
#define CHECK(x) if (!(x)) { std::printf("00c1ec60 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    CHECK(&reinterpret_cast<CItem*>(m)->CItem::GetName() == &g_EmptyCString);
    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);
    std::printf("PASS_00c1ec60\n");
    return 0;
}
