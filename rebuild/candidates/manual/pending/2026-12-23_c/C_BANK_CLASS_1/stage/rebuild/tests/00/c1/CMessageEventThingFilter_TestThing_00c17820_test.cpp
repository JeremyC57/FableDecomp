// 0x00C17820: SerialiseBankMetaData makes a parser from the writer, hands it to the bank data and returns the data's answer. Runs the row's own code.
#include <cstdio>
#include "../src/compiled/00/c1/CMessageEventThingFilter_TestThing_00c17820.cpp"
static PKSerialiseCWriter* g_writer = 0;
static CBankData* g_data = 0;
static int g_calls = 0;
static bool g_answer = false;
PKSerialiseCParser::PKSerialiseCParser(PKSerialiseCWriter* writer) : pReader(0), pWriter(writer) { g_writer = writer; }
bool CBankData::Transfer(PKSerialiseCParser& parser)
{
    ++g_calls;
    g_data = this;
    return parser.pReader == 0 && parser.pWriter == g_writer && g_answer;
}
int main()
{
    static long place[sizeof(CBankData) / 4 + 1];
    static int writer;
    CBankData* data = reinterpret_cast<CBankData*>(place);
    PKSerialiseCWriter* to = reinterpret_cast<PKSerialiseCWriter*>(&writer);
    g_answer = true;
    if (!SerialiseBankMetaData(data, to) || g_data != data || g_writer != to) { std::printf("00c17820_TEST FAIL\n"); return 1; }
    g_answer = false;
    if (SerialiseBankMetaData(data, to) || g_calls != 2) { std::printf("00c17820_TEST FAIL\n"); return 1; }
    std::printf("00c17820_TEST PASS\n");
    return 0;
}
