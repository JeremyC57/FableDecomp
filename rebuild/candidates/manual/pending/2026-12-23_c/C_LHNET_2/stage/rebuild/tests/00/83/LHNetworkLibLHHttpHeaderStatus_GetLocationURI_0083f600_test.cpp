// Behaviour test for 0x0083F600, on the row's own source: LHHttpHeaderStatus::GetLocationURI parses the location first, then returns a copy of the URI.
#include "../src/compiled/00/83/LHNetworkLibLHHttpHeaderStatus_GetLocationURI_0083f600.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets

namespace std {   // 0x005693B0, only declared by the row's source
template<> basic_string<char>& basic_string<char>::assign(const char* first, const char* last)
{
    unsigned int n = last - first; char* p = (char*)malloc(n + 1); memcpy(p, first, n); p[n] = 0; free(_M_start);
    _M_start = p; _M_finish = p + n; _M_end_of_storage._M_data = p + n + 1; return *this;
}
}

static int g_parsed;
void LHNetworkLib::LHHttpHeaderStatus::ParseLocationData() { ++g_parsed; hsHost = "www.example.net"; hsURI = "/index.html"; }

int main()
{
    int fails = 0;
    LHNetworkLib::LHHttpHeaderStatus s;
    std::string r = s.GetLocationURI();
    if (g_parsed != 1 || !(r == "/index.html")) fails |= 1;
    if (r.c_str() == s.hsHost.c_str() || r.c_str() == s.hsURI.c_str()) fails |= 2;
    printf(fails ? "0083f600_TEST FAIL %d\n" : "0083f600_TEST PASS\n", fails);
    return fails;
}
