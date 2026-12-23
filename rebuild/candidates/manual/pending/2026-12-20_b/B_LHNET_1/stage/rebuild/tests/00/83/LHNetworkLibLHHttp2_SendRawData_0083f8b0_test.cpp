// Behaviour test for 0x0083F8B0, on the row's own source: LHHttp2::SendRawData: no socket fails, else the block is sent and the count comes from the socket.
#define time TestTime_
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_SendRawData_0083f8b0.cpp"
#undef time
#include "stlport/fable_string_bodies.h"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define HostOf(raw) (*(LHNetworkLib::LSocket**)((raw) + 0x000))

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
    static char raw[sizeof(LHHttp2)], socket[sizeof(LSocket)]; LHHttp2* h = (LHHttp2*)raw;   // the four texts start empty
    new (raw + 0x04) std::string; new (raw + 0x14) std::string; new (raw + 0x4c) std::string; new (raw + 0x874) std::string; unsigned long sent = 7; char data[] = "0123456789";
    if (h->SendRawData(data, 10, &sent, true) != LH_FAIL || sent != 7 || g_sends) fails |= 1;
    HostOf(raw) = (LSocket*)socket; g_accept = 6;
    if (h->SendRawData(data, 10, &sent, false) != LH_OK || sent != 6 || g_sends != 1 || memcmp(g_data, data, 10) != 0) fails |= 2;
    printf(fails ? "0083f8b0_TEST FAIL %d\n" : "0083f8b0_TEST PASS\n", fails);
    return fails;
}
