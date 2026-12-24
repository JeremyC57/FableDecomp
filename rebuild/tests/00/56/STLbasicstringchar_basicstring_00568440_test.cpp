// Behaviour test for 0x00568440, on the row's own source: basic_string<char>::basic_string(const char*, const allocator<char>&) takes the text up to its terminator.
#include "../src/compiled/00/56/STLbasicstringchar_basicstring_00568440.cpp"
#include <stdio.h>

namespace std {   // 0x005672D0, only declared by the row's source
template<> template<> void basic_string<char>::_M_range_initialize<const char*>(const char* first, const char* last, const forward_iterator_tag&)
{
    _M_allocate_block(last - first + 1); memcpy(_M_start, first, last - first); _M_finish = _M_start + (last - first); *_M_finish = 0;
}
}

int main()
{
    int fails = 0;
    std::allocator<char> alloc;
    std::string a("one\0two", alloc), b("", alloc);
    if (a.size() != 3 || strcmp(a.c_str(), "one") != 0) fails |= 1;
    if (b.size() != 0 || b.c_str()[0] != 0) fails |= 2;
    printf(fails ? "00568440_TEST FAIL %d\n" : "00568440_TEST PASS\n", fails);
    return fails;
}
