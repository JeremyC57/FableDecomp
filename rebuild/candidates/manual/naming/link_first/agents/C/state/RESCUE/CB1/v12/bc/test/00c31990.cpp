// 0x00C31990: the constructor of the serialise parser for writing clears the reader and keeps the writer. Runs the row's own code.
#include <cstdio>
#include "../src/compiled/00/c3/CValueHolder00c31990_CValueHolder00c31990_00c31990.cpp"
int main()
{
    static int writer;
    PKSerialiseCParser parser(reinterpret_cast<PKSerialiseCWriter*>(&writer));
    if (parser.pReader != 0 || parser.pWriter != reinterpret_cast<PKSerialiseCWriter*>(&writer)) { std::printf("00c31990_TEST FAIL\n"); return 1; }
    std::printf("00c31990_TEST PASS\n");
    return 0;
}
