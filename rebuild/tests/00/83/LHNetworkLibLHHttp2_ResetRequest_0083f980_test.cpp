// Behaviour test for 0x0083F980, on the row's own source: LHHttp2::ResetRequest: empties the request and clears the four counts, nothing else.
#define time TestTime_
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_ResetRequest_0083f980.cpp"
#undef time
#include "stlport/fable_string_bodies.h"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define HostnameOf(raw) (*(std::string*)((raw) + 0x004))
#define PreparedRequestOf(raw) (*(std::string*)((raw) + 0x014))
#define RequestBytesSentOf(raw) (*(unsigned long*)((raw) + 0x020))
#define RequestLengthOf(raw) (*(unsigned long*)((raw) + 0x024))
#define CurrentHeaderPosOf(raw) (*(unsigned long*)((raw) + 0x870))
#define ProxyPortOf(raw) (*(unsigned long*)((raw) + 0x880))
#define DocumentEstimatedLengthOf(raw) (*(unsigned long*)((raw) + 0x894))
#define DocumentLengthOf(raw) (*(unsigned long*)((raw) + 0x898))

namespace std {   // only declared by the row's source; the rows only append
template<> void vector<char>::_M_fill_insert(char* position, unsigned int n, const char& value)
{
    unsigned int at = position - _M_start, old = _M_finish - _M_start; char v = value, *p = (char*)malloc(old + n);
    memcpy(p, _M_start, at); memset(p + at, v, n); memcpy(p + at + n, _M_start + at, old - at); free(_M_start);
    _M_start = p; _M_finish = p + old + n; _M_end_of_storage._M_data = _M_finish;
}
}

static int g_sends; static unsigned long g_accept; static char g_data[2048]; static long g_now = 1000;
LHNetworkLib::LAddress::LAddress() : ServerIP(0), ServerPort(0), TransportProtocol(LSP_NONE), TransportFlags(LSF_NONE) { }
bool LHNetworkLib::LSocket::Send(std::vector<char>& data, const LAddress& to, const LAddress& from)
{
    ++g_sends; if (&to == &from || data.size() > sizeof g_data) g_sends = 1000;
    memcpy(g_data, &data[0], data.size()); NrLastDataSent = data.size() < g_accept ? data.size() : g_accept; return true;
}
// What the other functions of the file refer to.
const char* g_DefaultUserAgentHeader = "User-Agent: Test";
LHNetworkLib::LSocket::~LSocket() { }
void LHNetworkLib::LHHttp2::ResetDocumentParts() { }
bool LHNetworkLib::LSocket::IsReadable(long) { return false; }
bool LHNetworkLib::LSocket::Receive(std::vector<char>&) { return false; }
extern "C" long __cdecl TestTime_(long* t) { if (t) *t = g_now; return g_now; }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LHHttp2)]; LHHttp2* h = (LHHttp2*)raw;   // the four texts start empty
    new (raw + 0x04) std::string; new (raw + 0x14) std::string; new (raw + 0x4c) std::string; new (raw + 0x874) std::string;
    PreparedRequestOf(raw) = "GET / HTTP/1.0"; HostnameOf(raw) = "host"; ProxyPortOf(raw) = 81; CurrentHeaderPosOf(raw) = 5;
    RequestBytesSentOf(raw) = 1; RequestLengthOf(raw) = 2; DocumentEstimatedLengthOf(raw) = 3; DocumentLengthOf(raw) = 4;
    h->ResetRequest();
    if (PreparedRequestOf(raw).size() || RequestBytesSentOf(raw) || RequestLengthOf(raw) || DocumentEstimatedLengthOf(raw) || DocumentLengthOf(raw)) fails |= 1;
    if (!(HostnameOf(raw) == "host") || ProxyPortOf(raw) != 81 || CurrentHeaderPosOf(raw) != 5) fails |= 2;
    printf(fails ? "0083f980_TEST FAIL %d\n" : "0083f980_TEST PASS\n", fails);
    return fails;
}
