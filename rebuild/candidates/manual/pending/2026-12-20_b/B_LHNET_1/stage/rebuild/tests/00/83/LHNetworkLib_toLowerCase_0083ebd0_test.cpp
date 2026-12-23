// Behaviour test for 0x0083EBD0, on the row's own source: toLowerCase: a lower-case copy of the text, the text itself unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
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
    std::string text("Content-Type: Text/HTML; Charset=UTF-8"), empty("");
    std::string lower = LHNetworkLib::toLowerCase(text);
    if (!(lower == "content-type: text/html; charset=utf-8")) fails |= 1;
    if (!(text == "Content-Type: Text/HTML; Charset=UTF-8")) fails |= 2;
    if (LHNetworkLib::toLowerCase(empty).size() != 0) fails |= 4;
    printf(fails ? "0083ebd0_TEST FAIL %d\n" : "0083ebd0_TEST PASS\n", fails);
    return fails;
}
