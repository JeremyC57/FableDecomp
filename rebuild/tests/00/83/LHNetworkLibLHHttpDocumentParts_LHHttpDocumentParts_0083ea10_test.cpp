// Behaviour test for 0x0083EA10, on the row's own source: ~LHHttpDocumentParts frees the buffer and clears pointer and size; the position stays.
#include "../src/compiled/00/83/LHNetworkLibLHHttpDocumentParts_LHHttpDocumentParts_0083ea10.cpp"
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
    static LHNetworkLib::LHHttpDocumentParts part;
    part.Buffer = new char[16]; part.BufferLength = 16; part.CurrBufPos = 7;
    part.~LHHttpDocumentParts();
    if (part.Buffer != 0 || part.BufferLength != 0 || part.CurrBufPos != 7) fails |= 1;
    part.BufferLength = 5; part.~LHHttpDocumentParts();                       // no buffer
    if (part.Buffer != 0 || part.BufferLength != 0) fails |= 2;
    printf(fails ? "0083ea10_TEST FAIL %d\n" : "0083ea10_TEST PASS\n", fails);
    return fails;
}
