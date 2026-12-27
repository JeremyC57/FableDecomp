#include <cstdio>
#include "../src/compiled/00/99/CMemoryDataOutputStream_GetPosition_009945b0.cpp"
// Behaviour test for CMemoryDataOutputStream::GetPosition() const (0x009945B0): returns CurrentPosition, +0x14 of the shared class.
int main()
{
    unsigned long object[6] = {1, 2, 3, 4, 5, 0x12345678};
    const CMemoryDataOutputStream* stream = reinterpret_cast<const CMemoryDataOutputStream*>(object);
    if (sizeof(object) != sizeof(CMemoryDataOutputStream) || stream->CMemoryDataOutputStream::GetPosition() != 0x12345678) { std::printf("AUTO_TINY_009945b0_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_009945b0_TEST PASS\n");
    return 0;
}
