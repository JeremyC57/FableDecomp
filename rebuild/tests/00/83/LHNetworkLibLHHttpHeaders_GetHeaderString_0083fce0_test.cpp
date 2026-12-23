// Behaviour test for 0x0083FCE0, on the row's own source: LHHttpHeaders::GetHeaderString: every header line and a line end; the default User-Agent line is added when there is none.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaders_GetHeaderString_0083fce0.cpp"
#include <stdio.h>

// What the other functions of the file refer to.
const char* g_DefaultUserAgentHeader = "User-Agent: Test";
LHNetworkLib::LSocket::~LSocket() { }
void LHNetworkLib::LHHttp2::ResetDocumentParts() { }
bool LHNetworkLib::LSocket::IsReadable(long) { return false; }
bool LHNetworkLib::LSocket::Receive(std::vector<char>&) { return false; }
bool LHNetworkLib::LSocket::Send(std::vector<char>&, const LAddress&, const LAddress&) { return false; }
LHNetworkLib::LAddress::LAddress() {}
template<class T, class A> void std::vector<T, A>::_M_fill_insert(iterator, size_type, const T&) {}

int main()
{
    int fails = 0;
    LHNetworkLib::LHHttpHeaders a, b;
    g_DefaultUserAgentHeader = "User-Agent: Test";
    a.AddHeader("Host: h"); a.HeaderString = "old";
    if (!(a.GetHeaderString() == "Host: h\r\nUser-Agent: Test\r\n") || a.HdrDocumentHeader.size() != 2) fails |= 1;
    if (!(a.GetHeaderString() == "Host: h\r\nUser-Agent: Test\r\n") || a.HdrDocumentHeader.size() != 2) fails |= 2;   // not added twice
    b.AddHeader("user-agent: mine");
    if (!(b.GetHeaderString() == "user-agent: mine\r\n") || !(b.HeaderString == "user-agent: mine\r\n")) fails |= 4;
    printf(fails ? "0083fce0_TEST FAIL %d\n" : "0083fce0_TEST PASS\n", fails);
    return fails;
}
