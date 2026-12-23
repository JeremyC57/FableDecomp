// Behaviour test for 0x0083FC00, on the row's own source: LHHttpHeaders::AddHeader(name, value) appends "name: value" and adds the colon only when the name has none.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaders_AddHeader_0083fc00.cpp"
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
    h.HeaderString = "kept";
    h.AddHeader("Host", "www.example.net"); h.AddHeader("Content-Length:", "42"); h.AddHeader("X", "");
    for (int i = 0; i < 20; ++i) h.AddHeader("N", "v");
    if (h.HdrDocumentHeader.size() != 23 || !(h.HdrDocumentHeader[0] == "Host: www.example.net") || !(h.HdrDocumentHeader[1] == "Content-Length: 42")) fails |= 1;
    if (!(h.HdrDocumentHeader[2] == "X: ") || !(h.HdrDocumentHeader[22] == "N: v") || !(h.HeaderString == "kept")) fails |= 2;
    printf(fails ? "0083fc00_TEST FAIL %d\n" : "0083fc00_TEST PASS\n", fails);
    return fails;
}
