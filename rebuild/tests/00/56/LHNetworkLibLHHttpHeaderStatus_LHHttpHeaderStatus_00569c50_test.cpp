// Behaviour test for 0x00569C50, on the row's own source: LHHttpHeaderStatus() gives an undefined server code, empty texts, no header lines and port 0.
#include "../src/compiled/00/56/LHNetworkLibLHHttpHeaderStatus_LHHttpHeaderStatus_00569c50.cpp"
#include <stdio.h>

namespace std {   // 0x005693B0, only declared by the row's source
template<> basic_string<char>& basic_string<char>::assign(const char* first, const char* last)
{
    unsigned int n = last - first; char* p = (char*)malloc(n + 1); memcpy(p, first, n); p[n] = 0; free(_M_start);
    _M_start = p; _M_finish = p + n; _M_end_of_storage._M_data = p + n + 1; return *this;
}
}

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LHHttpHeaderStatus)]; memset(raw, 0x5a, sizeof raw);
    LHHttpHeaderStatus* s = new (raw) LHHttpHeaderStatus;
    if (s->hsServerCode != HTTP_NOT_DEFINED || s->hsPort != 0 || s->hsDocumentSize != 0x5a5a5a5a) fails |= 1;
    if (s->hsLocation.size() || s->hsHost.size() || s->hsURI.size() || s->hsLocation.c_str()[0] || s->hsHost.c_str()[0] || s->hsURI.c_str()[0]) fails |= 2;
    if (s->hsDocumentHeader.HdrDocumentHeader.size() || s->hsDocumentHeader.HeaderString.size()) fails |= 4;
    printf(fails ? "00569c50_TEST FAIL %d\n" : "00569c50_TEST PASS\n", fails);
    return fails;
}
