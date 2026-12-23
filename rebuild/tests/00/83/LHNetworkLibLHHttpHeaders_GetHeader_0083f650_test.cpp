// Behaviour test for 0x0083F650, on the row's own source: LHHttpHeaders::GetHeader: the value of the first header line that starts with the name; "" without one.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaders_GetHeader_0083f650.cpp"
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
    LHNetworkLib::LHHttpHeaders h, none;
    h.AddHeader("HTTP/1.1 200 OK"); h.AddHeader("Content-Length:   1234"); h.AddHeader("Location:http://example.org/x"); h.AddHeader(":odd"); h.AddHeader("content-length: 9");
    if (!(h.GetHeader("content-length") == "1234") || !(h.GetHeader("Location") == "http://example.org/x")) fails |= 1;
    if (!(h.GetHeader("HTTP/1.1") == "HTTP/1.1 200 OK") || !(h.GetHeader(":odd") == ":odd")) fails |= 2;    // no ':' past column 0: the whole line
    if (h.GetHeader("Server").size() != 0 || none.GetHeader("x").size() != 0) fails |= 4;
    printf(fails ? "0083f650_TEST FAIL %d\n" : "0083f650_TEST PASS\n", fails);
    return fails;
}
