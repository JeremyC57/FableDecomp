// Behaviour test for 0x0083EA50, on the row's own source: LHHttp2::IsDataAvailable: no socket is an error, else the socket is asked with time-out 0.
#include "../src/compiled/00/83/LHHttp2_IsDataAvailable_0083ea50.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define HostOf(raw) (*(LHNetworkLib::LSocket**)((raw) + 0x000))

static bool g_readable; static int g_calls; static long g_timeout = -5;
bool LHNetworkLib::LSocket::IsReadable(long timeoutMs) { ++g_calls; g_timeout = timeoutMs; return g_readable; }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LHHttp2)], socket[sizeof(LSocket)]; LHHttp2* h = (LHHttp2*)raw;
    if (h->IsDataAvailable() != LH_ERROR || g_calls != 0) fails |= 1;
    HostOf(raw) = (LSocket*)socket; g_readable = true;
    if (h->IsDataAvailable() != LH_OK || g_calls != 1 || g_timeout != 0) fails |= 2;
    g_readable = false;
    if (h->IsDataAvailable() != LH_FAIL || g_calls != 2) fails |= 4;
    printf(fails ? "0083ea50_TEST FAIL %d\n" : "PARITY_OK\n", fails);
    return fails;
}
