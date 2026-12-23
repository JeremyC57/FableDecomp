// Behaviour test for CBufferedFileDataOutputStream::GetPosition (0x00994510); runs the row's own code: the long at +0x20.
#include "../src/compiled/00/99/CBufferedFileDataOutputStream_GetPosition_00994510.cpp"      // the row's own code
#include <cstdio>
int main()
{
    static long object[9]; for (int i = 0; i < 9; ++i) object[i] = 100 + i;
    if (reinterpret_cast<CBufferedFileDataOutputStream*>(object)->CBufferedFileDataOutputStream::GetPosition() != 108) { std::printf("AUTO_TINY_00994510_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_00994510_TEST PASS\n");
    return 0;
}
