// Behaviour test for 0x00841EE0, on the row's own source: LAddress(name, port): the name and port given, address, protocol and flags zero.
#include "../src/compiled/00/84/LHNetworkLibLAddress_LAddress_00841ee0.cpp"
#include <stdio.h>

// What LHHttp2::Open in the same file refers to.
LHNetworkLib::LSocket::LSocket() { }
bool LHNetworkLib::LSocket::Open(LAddress&, LAddress&, LSOCKET_PROTOCOL) { return false; }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LAddress)]; memset(raw, 0x5a, sizeof raw); std::string name("www.example.net");
    LAddress* a = new (raw) LAddress(name, 8080);
    if (!(a->ServerName == "www.example.net") || a->ServerName.c_str() == name.c_str() || a->ServerPort != 8080) fails |= 1;
    if (a->ServerIP || a->TransportProtocol || a->TransportFlags) fails |= 2;
    printf(fails ? "00841ee0_TEST FAIL %d\n" : "00841ee0_TEST PASS\n", fails);
    return fails;
}
