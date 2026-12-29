// Behaviour test for 0x00C04F90 set_data_type(s) of zlib trees.c, reached through a caller that asks for the unknown type 2, linked with the row object.
#include <cstdio>
extern "C" void set_data_type_caller(void* s);
static unsigned char s_state[0x16b8];                                         // deflate_state
static unsigned short& Freq(int n) { return *(unsigned short*)(s_state + 0x8c + 4 * n); }
static int Type() { s_state[0x1c] = 2; set_data_type_caller(s_state); return s_state[0x1c]; }

int main()
{
    Freq('a') = 400; Freq(3) = 100;
    bool ok = Type() == 1;                                                    // 100 is not more than a quarter of 400: text
    Freq(200) = 1; ok &= Type() == 0;                                         // 101 is
    Freq(200) = 0; Freq(256) = 5000; ok &= Type() == 1;                       // the end code is no literal
    Freq(6) = 1; ok &= Type() == 0; Freq(6) = 0;
    Freq(7) = 4; ok &= Type() == 1; Freq(127) = 40; ok &= Type() == 1; Freq(128) = 12; ok &= Type() == 0;   // the borders 7 and 128
    Freq(128) = 0; Freq(255) = 12; ok &= Type() == 0;
    std::printf(ok ? "00c04f90_TEST PASS\n" : "00c04f90_TEST FAIL\n");
    return ok ? 0 : 1;
}
