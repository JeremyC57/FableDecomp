// Behaviour test for 0x0083FBC0, on the row's own source: LHHttpHeaders::Reset empties the header text and drops every line.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaders_Reset_0083fbc0.cpp"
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
    LHNetworkLib::LHHttpHeaders h;
    h.HeaderString = "Host: x"; h.HdrDocumentHeader.push_back(std::string("one")); h.HdrDocumentHeader.push_back(std::string("two"));
    h.Reset();
    if (h.HeaderString.size() || h.HdrDocumentHeader.size()) fails |= 1;
    h.HdrDocumentHeader.push_back(std::string("three")); h.Reset(); h.Reset();
    if (h.HdrDocumentHeader.size() || h.HeaderString.c_str()[0]) fails |= 2;
    printf(fails ? "0083fbc0_TEST FAIL %d\n" : "0083fbc0_TEST PASS\n", fails);
    return fails;
}
