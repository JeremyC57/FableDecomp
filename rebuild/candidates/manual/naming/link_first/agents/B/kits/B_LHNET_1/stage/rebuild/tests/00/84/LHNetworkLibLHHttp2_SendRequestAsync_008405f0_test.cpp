// Behaviour test for 0x008405F0, on the row's own source: LHHttp2::SendRequestAsync: at most 1024 bytes a call, the end of a request, a stalled socket and its time-out.
#define time TestTime_
#include "../src/compiled/00/84/LHNetworkLibLHHttp2_SendRequestAsync_008405f0.cpp"
#undef time
#include "stlport/fable_string_bodies.h"
#include <stdio.h>

// the members are private: they are read at their retail offsets
#define HostOf(raw) (*(LHNetworkLib::LSocket**)((raw) + 0x000))
#define PreparedRequestOf(raw) (*(std::string*)((raw) + 0x014))
#define RequestBytesSentOf(raw) (*(unsigned long*)((raw) + 0x020))
#define RequestLengthOf(raw) (*(unsigned long*)((raw) + 0x024))
#define ReceivedHeadersOf(raw) (*(LHNetworkLib::LHHttpHeaders*)((raw) + 0x040))
#define TimeOutValueOf(raw) (*(unsigned long*)((raw) + 0x058))
#define ActionStartTimeOf(raw) (*(unsigned long*)((raw) + 0x05C))
#define ActionStartedOf(raw) (*(bool*)((raw) + 0x060))
#define CurrentActionOf(raw) (*(unsigned short*)((raw) + 0x062))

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
    new (raw + 0x04) std::string; new (raw + 0x14) std::string; new (raw + 0x4c) std::string; new (raw + 0x874) std::string; HostOf(raw) = (LSocket*)socket; TimeOutValueOf(raw) = 30;
    if (h->SendRequestAsync() != HTTP_STATUS_NO_REQUEST_PREPARED) fails |= 1;
    static char text[1501]; for (int i = 0; i < 1500; ++i) text[i] = (char)('a' + i % 26);
    PreparedRequestOf(raw) = text; RequestLengthOf(raw) = 1500; g_accept = 5000;
    if (h->SendRequestAsync() != HTTP_STATUS_SENDING_REQUEST || RequestBytesSentOf(raw) != 1024 || memcmp(g_data, text, 1024) != 0) fails |= 2;
    if (!ActionStartedOf(raw) || ActionStartTimeOf(raw) != 1000) fails |= 4;
    if (h->SendRequestAsync() != HTTP_STATUS_SENDING_REQUEST || RequestBytesSentOf(raw) != 1500 || memcmp(g_data, text + 1024, 476) != 0) fails |= 8;
    ReceivedHeadersOf(raw).HeaderString = "old"; ReceivedHeadersOf(raw).HdrDocumentHeader.push_back(std::string("line"));
    if (h->SendRequestAsync() != HTTP_STATUS_REQUEST_SENT || PreparedRequestOf(raw).size() || RequestLengthOf(raw) || ActionStartedOf(raw) || CurrentActionOf(raw) != 1) fails |= 16;
    if (ReceivedHeadersOf(raw).HeaderString.size() || ReceivedHeadersOf(raw).HdrDocumentHeader.size()) fails |= 32;
    PreparedRequestOf(raw) = "GET"; RequestLengthOf(raw) = 3; g_accept = 0; ActionStartedOf(raw) = true; ActionStartTimeOf(raw) = 1000; g_now = 1030;
    if (h->SendRequestAsync() != HTTP_STATUS_SENDING_REQUEST || RequestBytesSentOf(raw)) fails |= 64;
    g_now = 1031;
    if (h->SendRequestAsync() != HTTP_STATUS_TIMEOUT_ERROR || PreparedRequestOf(raw).size() || g_sends != 4) fails |= 128;
    printf(fails ? "008405f0_TEST FAIL %d\n" : "008405f0_TEST PASS\n", fails);
    return fails;
}
