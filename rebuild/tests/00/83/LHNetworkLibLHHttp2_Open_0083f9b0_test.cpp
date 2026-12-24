// Behaviour test for 0x0083F9B0, on the row's own source: LHHttp2::Open: 1 and no socket without a host name; else a socket is made and opened to the proxy (when one is set) or the
// host, always from ANY:0 over TCP; 0 when the socket opens, 3 when not. The members are private: they are read at their retail offsets.
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_Open_0083f9b0.cpp"
#include <stdio.h>

static int g_made, g_opened, g_protocol; static bool g_answer; static char g_remote[64], g_local[64]; static int g_ports[2];
LHNetworkLib::LSocket::LSocket() { ++g_made; }
bool LHNetworkLib::LSocket::Open(LAddress& remote, LAddress& local, LSOCKET_PROTOCOL protocol)
{
    ++g_opened; strcpy(g_remote, remote.ServerName.c_str()); strcpy(g_local, local.ServerName.c_str());
    g_ports[0] = remote.ServerPort; g_ports[1] = local.ServerPort; g_protocol = protocol; return g_answer;
}

static char raw[sizeof(LHNetworkLib::LHHttp2)];
template<class T> static T& At(unsigned int offset) { return *(T*)(raw + offset); }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    LHHttp2* h = (LHHttp2*)raw;
    new (raw + 0x04) std::string; new (raw + 0x874) std::string;
    if (h->Open() != LH_FALSE || At<void*>(0) || g_made || g_opened) fails |= 1;
    At<std::string>(0x04) = "www.example.net"; At<unsigned short>(0x10) = 80; g_answer = true;
    if (h->Open() != LH_OK || !At<void*>(0) || g_made != 1 || g_opened != 1) fails |= 2;
    if (strcmp(g_remote, "www.example.net") || g_ports[0] != 80 || strcmp(g_local, "ANY") || g_ports[1] || g_protocol != LSP_TCP) fails |= 4;
    At<std::string>(0x874) = "proxy"; At<unsigned long>(0x880) = 0x18080; g_answer = false;
    if (h->Open() != LH_FAIL || g_made != 2 || g_opened != 2) fails |= 8;
    if (strcmp(g_remote, "proxy") || g_ports[0] != 0x8080 || strcmp(g_local, "ANY")) fails |= 16;
    printf(fails ? "0083f9b0_TEST FAIL %d\n" : "0083f9b0_TEST PASS\n", fails);
    return fails;
}
