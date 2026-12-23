// Behaviour test for 0x00840B60, on the row's own source: LHHttp2::GetHeader copies the received header lines and reads server code, location, length and encoding from them.
#include "../src/compiled/00/84/LHNetworkLibLHHttp2_GetHeader_00840b60.cpp"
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

static union { double align; char bytes[sizeof(LHNetworkLib::LHHttp2)]; } g_room[2];
static LHNetworkLib::LHHttp2& Request(int i) { return *(LHNetworkLib::LHHttp2*)&g_room[i]; }
static LHNetworkLib::LHHttpHeaders& Received(int i) { return *(LHNetworkLib::LHHttpHeaders*)(g_room[i].bytes + 0x40); }        // LHHttp2::ReceivedHeaders, private
static LHNetworkLib::HTTP_TRANSFER_ENCODING& Encoding(int i) { return *(LHNetworkLib::HTTP_TRANSFER_ENCODING*)(g_room[i].bytes + 0x890); }   // DocumentEncoding, private

int main()
{
    int fails = 0;
    LHNetworkLib::LHHttp2 &r = Request(0), &none = Request(1); Encoding(0) = Encoding(1) = LHNetworkLib::ENCODING_NONE;
    LHNetworkLib::LHHttpHeaderStatus s, t;
    Received(0).AddHeader("ServerCode: HTTP/1.1 302 Found"); Received(0).AddHeader("Location: http://a/b"); Received(0).AddHeader("Content-Length: 77");
    Received(0).AddHeader("Transfer-Encoding: Chunked");
    if (r.GetHeader(s) != LHNetworkLib::HTTP_STATUS_OK || s.hsDocumentHeader.HdrDocumentHeader.size() != 4) fails |= 1;
    if (s.hsServerCode != 302 || !(s.hsLocation == "http://a/b") || s.hsDocumentSize != 77 || Encoding(0) != LHNetworkLib::CHUNKED) fails |= 2;
    t.hsDocumentSize = 5;
    if (none.GetHeader(t) != LHNetworkLib::HTTP_STATUS_OK || t.hsDocumentSize != 5 || Encoding(1) != LHNetworkLib::ENCODING_NONE) fails |= 4;   // no lines: nothing is read
    printf(fails ? "00840b60_TEST FAIL %d\n" : "00840b60_TEST PASS\n", fails);
    return fails;
}
