// Behaviour test for 0x0083FB20, on the row's own source: LHHttp2::Open(host, port) stores both, then returns what Open() returns.
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_SetConnectionDetails_0083fb20.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define HostnameOf(raw) (*(std::string*)((raw) + 0x004))
#define PortOf(raw) (*(unsigned short*)((raw) + 0x010))

static LHNetworkLib::LHHttp2* g_opened;
LHNetworkLib::LH_RETURN LHNetworkLib::LHHttp2::Open() { char* raw = (char*)this; g_opened = HostnameOf(raw) == "www.example.net" && PortOf(raw) == 8080 ? this : 0; return LH_FAIL; }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LHHttp2)]; LHHttp2* h = (LHHttp2*)raw;   // the four texts start empty
    new (raw + 0x04) std::string; new (raw + 0x14) std::string; new (raw + 0x4c) std::string; new (raw + 0x874) std::string;
    if (h->Open(std::string("www.example.net"), 8080) != LH_FAIL || g_opened != h) fails |= 1;
    if (!(HostnameOf(raw) == "www.example.net") || PortOf(raw) != 8080) fails |= 2;
    printf(fails ? "0083fb20_TEST FAIL %d\n" : "0083fb20_TEST PASS\n", fails);
    return fails;
}
