// Behaviour test for 0x0083FF80, on the row's own source: LHHttp2::Reset destroys the socket, empties the texts and both header sets, resets the document parts and zeroes the transfer state;
// Port, RequestLength, TimeOutValue and CurrentHeaderPart keep their values. The members are private: they are read at their retail offsets.
#define time TestTime_
#include "../src/compiled/00/83/LHNetworkLibLHHttp2_Reset_0083ff80.cpp"
#undef time
#include "stlport/fable_string_bodies.h"
#include <stdio.h>

namespace std {   // only declared by the row's source; the rows only append
template<> void vector<char>::_M_fill_insert(char* position, unsigned int n, const char& value)
{
    unsigned int at = position - _M_start, old = _M_finish - _M_start; char v = value, *p = (char*)malloc(old + n);
    memcpy(p, _M_start, at); memset(p + at, v, n); memcpy(p + at + n, _M_start + at, old - at); free(_M_start);
    _M_start = p; _M_finish = p + old + n; _M_end_of_storage._M_data = _M_finish;
}
}

static int g_destroyed, g_parts;
LHNetworkLib::LSocket::~LSocket() { ++g_destroyed; }
void LHNetworkLib::LHHttp2::ResetDocumentParts() { ++g_parts; }
// What the other functions of the file refer to.
const char* g_DefaultUserAgentHeader = "User-Agent: Test";
LHNetworkLib::LAddress::LAddress() : ServerIP(0), ServerPort(0), TransportProtocol(LSP_NONE), TransportFlags(LSF_NONE) { }
bool LHNetworkLib::LSocket::Send(std::vector<char>&, const LAddress&, const LAddress&) { return false; }
bool LHNetworkLib::LSocket::IsReadable(long) { return false; }
bool LHNetworkLib::LSocket::Receive(std::vector<char>&) { return false; }
extern "C" long __cdecl TestTime_(long* t) { if (t) *t = 0; return 0; }

static char raw[sizeof(LHNetworkLib::LHHttp2)];
template<class T> static T& At(unsigned int offset) { return *(T*)(raw + offset); }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    LHHttp2* h = (LHHttp2*)raw;
    const unsigned int texts[] = { 0x04, 0x14, 0x34, 0x4c, 0x874 };   // Hostname, PreparedRequest, the two HeaderStrings, ProxyHost
    memset(raw, 0x5a, sizeof raw);
    for (int i = 0; i < 5; ++i) new (raw + texts[i]) std::string("text");
    for (int i = 0; i < 2; ++i) { memset(raw + (i ? 0x40 : 0x28), 0, 12); At<std::vector<std::string> >(i ? 0x40 : 0x28).push_back(std::string("A: b")); }
    At<void*>(0) = malloc(sizeof(LSocket));
    h->Reset();
    if (g_destroyed != 1 || At<void*>(0) != 0 || g_parts != 1) fails |= 1;
    for (int i = 0; i < 5; ++i) if (At<std::string>(texts[i]).size() != 0) fails |= 2;
    if (At<std::vector<std::string> >(0x28).size() != 0 || At<std::vector<std::string> >(0x40).size() != 0) fails |= 4;
    if (At<int>(0x20) || At<int>(0x5c) || At<char>(0x60) || At<short>(0x62) || At<int>(0x64) || At<int>(0x870) || At<int>(0x880)) fails |= 8;
    if (At<int>(0x894) || At<int>(0x898) || At<int>(0x109c) || At<char>(0x10a0)) fails |= 16;
    for (int i = 0; i < 2048; ++i) if (raw[0x89c + i]) fails |= 32;
    if (At<short>(0x10) != 0x5a5a || At<int>(0x24) != 0x5a5a5a5a || At<int>(0x58) != 0x5a5a5a5a || raw[0x70] != 0x5a || raw[0x86f] != 0x5a) fails |= 64;   // kept
    h->Reset();   // no socket: nothing is destroyed twice
    if (g_destroyed != 1 || g_parts != 2) fails |= 128;
    printf(fails ? "0083ff80_TEST FAIL %d\n" : "0083ff80_TEST PASS\n", fails);
    return fails;
}
