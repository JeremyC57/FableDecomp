// Behaviour test for 0x00C8DBB0 _v_readstring(o, buf, bytes) of info.c: one 8-bit field a letter, linked with the row object.
#include <cstdio>
#include <cstring>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static long g_in[80]; static int g_want[80]; static int g_count = 0, g_pos = 0; static bool g_bitsok = true; static oggpack_buffer* g_opb = 0;
static void Put(long value, int bits) { g_in[g_count] = value; g_want[g_count] = bits; ++g_count; }
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits)   // stub: hands out the prepared fields and checks their widths
{
    if (g_pos >= g_count) { g_bitsok = false; return -1; }
    g_bitsok &= g_want[g_pos] == bits && b == g_opb;
    return g_in[g_pos++];
}
extern "C" void __cdecl _v_readstring_caller(oggpack_buffer* o, char* buf, int bytes);

int main()
{
    static oggpack_buffer opb; g_opb = &opb; char buf[6]; memset(buf, '#', sizeof(buf));
    Put('X', 8); Put('i', 8); Put('p', 8); Put('h', 8); Put('!', 8);
    _v_readstring_caller(&opb, buf, 4);
    bool ok = memcmp(buf, "Xiph##", 6) == 0 && g_pos == 4 && g_bitsok;
    _v_readstring_caller(&opb, buf, 0);
    ok &= memcmp(buf, "Xiph##", 6) == 0 && g_pos == 4;
    std::printf(ok ? "00c8dbb0_TEST PASS\n" : "00c8dbb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
