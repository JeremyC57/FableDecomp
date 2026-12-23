// The constructor clears the three words of the row and nothing behind them.
#include "../src/compiled/00/c4/CIndexBuffer_CIndexBuffer_00c42a60.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c42a60 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 1, 2, 3, 0x4444 }; CTableRow* row = new (m) CTableRow;
    CHECK(static_cast<void*>(row) == m && m[0] == 0 && m[1] == 0 && m[2] == 0 && m[3] == 0x4444);
    m[0] = 0;
    std::printf("PASS_00c42a60\n");
    return 0;
}
