// Behaviour test of 0x00C2D0C0 CAtmosLimits::CAtmosLimits, run on the row's own object: the two values are stored in order, nothing behind them is written.
#include <stdio.h>
#include <new>
struct CAtmosLimits { CAtmosLimits(long first, long second); long m_first, m_second; };
int main()
{
    long raw[4] = { 0x11111111, 0x22222222, 0x33333333, 0x44444444 };
    CAtmosLimits* p = new (raw + 1) CAtmosLimits(0, 7);
    bool ok = (void*)p == raw + 1 && raw[0] == 0x11111111 && raw[1] == 0 && raw[2] == 7 && raw[3] == 0x44444444;
    new (raw) CAtmosLimits(-5, 0x12345678); ok = ok && raw[0] == -5 && raw[1] == 0x12345678 && raw[2] == 7;
    printf(ok ? "PASS_00c2d0c0\n" : "FAIL_00c2d0c0\n"); return !ok;
}
