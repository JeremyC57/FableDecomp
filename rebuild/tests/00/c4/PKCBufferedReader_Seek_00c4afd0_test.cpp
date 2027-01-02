// Behaviour test for 0x00C4AFD0 PKCBufferedReader::Seek(offset, origin): current (0) / end (1) / start (2) relative offsets become absolute and are sought; unknown origins and negative results fail without seeking
#include <cstdio>
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
#define FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
#include "libpk/PKCBufferedReader.h"
// The row's own object holds Seek(long, ESeekOrigin). The other Seek, 0x00C4AA40, is a stand-in that writes down the absolute offset.
static unsigned long g_lastSeek; static int g_seeks; static void* g_reader;
bool PKCBufferedReader::Seek(unsigned long offset) { ++g_seeks; g_lastSeek = offset; return this == g_reader && offset <= m_size; }
int main()
{
    static unsigned char bytes[sizeof(PKCBufferedReader)]; PKCBufferedReader& r = *(PKCBufferedReader*)bytes; g_reader = bytes;      // no constructor is needed: the function reads four members
    for (unsigned i = 0; i < sizeof bytes; ++i) bytes[i] = 0x11;
    r.m_blockSize = 0x100; r.m_size = 0x1000; r.m_firstBlock = 3; r.m_position = 0x10;
    if (!r.Seek(5, SEEK_ORIGIN_CURRENT) || g_lastSeek != 0x315) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (!r.Seek(-0x10, SEEK_ORIGIN_END) || g_lastSeek != 0xff0) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (!r.Seek(0x20, SEEK_ORIGIN_START) || g_lastSeek != 0x20) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (r.Seek(-1, SEEK_ORIGIN_START) || g_seeks != 3) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (r.Seek(0, (ESeekOrigin)3) || g_seeks != 3) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (r.Seek(0x10, SEEK_ORIGIN_END) || g_seeks != 4) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    if (!r.Seek(-0x310, SEEK_ORIGIN_CURRENT) || g_lastSeek != 0 || r.Seek(-0x311, SEEK_ORIGIN_CURRENT) || g_seeks != 5) { std::printf("00c4afd0_TEST FAIL\n"); return 1; }
    std::printf("00c4afd0_TEST PASS\n");
    return 0;
}