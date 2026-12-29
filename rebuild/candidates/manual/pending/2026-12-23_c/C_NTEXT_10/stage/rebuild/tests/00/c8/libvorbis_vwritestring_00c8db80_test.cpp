// Behaviour test for 0x00C8DB80 _v_writestring(o, s, bytes) of info.c: one 8-bit field a letter, linked with the row object.
#include <cstdio>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static unsigned long g_value[80]; static int g_bits[80]; static int g_n = 0; static oggpack_buffer* g_opb = 0; static bool g_same = true;
extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits)   // stub: records the fields
{
    if (g_n == 0) g_opb = b; else g_same &= g_opb == b;
    if (g_n < 80) { g_value[g_n] = value; g_bits[g_n] = bits; }
    ++g_n;
}
static bool Field(int i, unsigned long value, int bits) { return i < g_n && g_value[i] == value && g_bits[i] == bits; }
extern "C" void __cdecl _v_writestring_caller(oggpack_buffer* o, char* s, int bytes);

int main()
{
    static oggpack_buffer opb; char text[] = "vorbis";
    _v_writestring_caller(&opb, text, 6);
    bool ok = g_n == 6 && g_opb == &opb && g_same;
    for (int i = 0; i < 6; ++i) ok &= Field(i, text[i], 8);
    g_n = 0;
    _v_writestring_caller(&opb, text, 0);
    ok &= g_n == 0;
    _v_writestring_caller(&opb, text + 2, 1);
    ok &= g_n == 1 && Field(0, 'r', 8);
    std::printf(ok ? "00c8db80_TEST PASS\n" : "00c8db80_TEST FAIL\n");
    return ok ? 0 : 1;
}
