// Behaviour test for 0x0083F420, on the row's own source: LHHttpHeaderStatus::ParseLocationData splits the location into host, port and URI.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaderStatus_ParseLocationData_0083f420.cpp"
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

static void Parse(LHNetworkLib::LHHttpHeaderStatus& s, const char* location, const char* uri)
{
    s.hsLocation = location; s.hsURI = uri; s.hsPort = 7; s.ParseLocationData();
}

int main()
{
    int fails = 0;
    LHNetworkLib::LHHttpHeaderStatus a, b, c;
    Parse(a, "http://h:81/x", "old");
    if (a.hsPort != 81 || !(a.hsURI == "x") || a.hsHost.c_str()[0] != 'h') fails |= 1;
    Parse(b, "srv/page", "old");                            // no colon: npos is the length, so the host keeps the rest
    if (b.hsPort != 80 || !(b.hsURI == "page") || !(b.hsHost == "srv/page")) fails |= 2;
    Parse(c, "x", "");                                      // no URI: nothing happens
    if (c.hsPort != 7 || c.hsHost.size() != 0) fails |= 4;
    printf(fails ? "0083f420_TEST FAIL %d\n" : "0083f420_TEST PASS\n", fails);
    return fails;
}
