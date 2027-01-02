import os,glob
W=os.environ['W']+'/'; D='w/V4/ts3/'; p=glob.glob(W+'rebuild/tests/00/c4/*_00c4afd0_test.cpp')[0]; b=open(p,encoding='latin1').read()
i=b.index('enum ESeekOrigin'); j=b.index('int main()'); k=b.index('    PKCBufferedReader r;'); l=b.index('\n',b.index('r.m_blockSize = 0x100'))+1
n=b[:i]+'''#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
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
'''+b[l:].replace('r.m_lastSeek','g_lastSeek').replace('r.m_seeks','g_seeks')
n=n.replace('    std::printf("00c4afd0_TEST PASS','    if (!r.Seek(-0x310, SEEK_ORIGIN_CURRENT) || g_lastSeek != 0 || r.Seek(-0x311, SEEK_ORIGIN_CURRENT) || g_seeks != 5) { std::printf("00c4afd0_TEST FAIL\\n"); return 1; }\n    std::printf("00c4afd0_TEST PASS')
q=D+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1').write(n)
