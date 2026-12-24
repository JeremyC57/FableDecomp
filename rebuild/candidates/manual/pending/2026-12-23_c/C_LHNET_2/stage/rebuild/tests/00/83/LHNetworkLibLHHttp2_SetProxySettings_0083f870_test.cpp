// Behaviour test for 0x0083F870, on the row's own source: LHHttp2::SetProxySettings stores the proxy host and port.
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_SetProxySettings_0083f870.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define ProxyHostOf(raw) (*(std::string*)((raw) + 0x874))
#define ProxyPortOf(raw) (*(unsigned long*)((raw) + 0x880))

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LHHttp2)]; LHHttp2* h = (LHHttp2*)raw;   // the four texts start empty
    new (raw + 0x04) std::string; new (raw + 0x14) std::string; new (raw + 0x4c) std::string; new (raw + 0x874) std::string;
    std::string host("proxy.example.net");
    h->SetProxySettings(host, 65535);
    if (!(ProxyHostOf(raw) == "proxy.example.net") || ProxyHostOf(raw).c_str() == host.c_str() || ProxyPortOf(raw) != 65535) fails |= 1;
    h->SetProxySettings(ProxyHostOf(raw), 80); h->SetProxySettings(std::string("p"), 8080);
    if (!(ProxyHostOf(raw) == "p") || ProxyPortOf(raw) != 8080) fails |= 2;
    printf(fails ? "0083f870_TEST FAIL %d\n" : "0083f870_TEST PASS\n", fails);
    return fails;
}
