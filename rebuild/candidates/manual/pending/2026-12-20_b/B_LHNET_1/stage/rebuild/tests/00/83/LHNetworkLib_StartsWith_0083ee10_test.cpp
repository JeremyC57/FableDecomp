// Behaviour test for 0x0083EE10, on the row's own source: StartsWith: a prefix test without regard to case.
#include "../src/compiled/00/83/LHNetworkLib_StartsWith_0083ee10.cpp"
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

static bool Test(const char* text, const char* prefix) { return LHNetworkLib::StartsWith(std::string(text), std::string(prefix)); }

int main()
{
    int fails = 0;
    if (!Test("HTTP/1.1 200 OK", "http/") || !Test("Content-Length: 5", "CONTENT-LENGTH:") || !Test("same", "SAME")) fails |= 1;
    if (!Test("abc", "") || Test("ab", "abc") || Test("Location: x", "Host:")) fails |= 2;
    printf(fails ? "0083ee10_TEST FAIL %d\n" : "0083ee10_TEST PASS\n", fails);
    return fails;
}
