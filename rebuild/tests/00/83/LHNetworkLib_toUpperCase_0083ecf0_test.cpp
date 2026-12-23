// Behaviour test for 0x0083ECF0, on the row's own source: toUpperCase: an upper-case copy of the text, the text itself unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toUpperCase_0083ecf0.cpp"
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
    std::string text("Content-Type: text/html; q=0.9"), empty("");
    std::string upper = LHNetworkLib::toUpperCase(text);
    if (!(upper == "CONTENT-TYPE: TEXT/HTML; Q=0.9")) fails |= 1;
    if (!(text == "Content-Type: text/html; q=0.9")) fails |= 2;
    if (LHNetworkLib::toUpperCase(empty).size() != 0) fails |= 4;
    printf(fails ? "0083ecf0_TEST FAIL %d\n" : "0083ecf0_TEST PASS\n", fails);
    return fails;
}
