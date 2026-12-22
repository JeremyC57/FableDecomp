// Test for 0x00777F80 std::basic_string<char>::push_back: links the row's object and appends one character at a time. Checks the text,
// the terminator, each request the row makes of reserve (size + max(size, 1), only when the block is full) and the block that results.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_requests = 0;
static unsigned int g_lastRequest = 0;
namespace std {
template <class _CharT> class char_traits { };
template <class _Tp> class allocator { };
template <class _CharT, class _Traits, class _Alloc> class basic_string {
public:
    _CharT* _M_start;
    _CharT* _M_finish;
    _CharT* _M_end_of_storage;
    void push_back(_CharT __c);                                 // from the row's object
    void reserve(unsigned int __n);                             // the row's callee 0x00777DB0
};
template <class _CharT, class _Traits, class _Alloc> void basic_string<_CharT, _Traits, _Alloc>::reserve(unsigned int __n)
{
    ++g_requests; g_lastRequest = __n;
    unsigned int size = _M_finish - _M_start;
    _CharT* block = (_CharT*)malloc(__n + 1);
    memcpy(block, _M_start, size); block[size] = 0; free(_M_start);
    _M_start = block; _M_finish = block + size; _M_end_of_storage = block + __n + 1;
}
template class basic_string<char, char_traits<char>, allocator<char> >;
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CText;

int main()
{
    CText s;
    s._M_start = (char*)malloc(1); *s._M_start = 0; s._M_finish = s._M_start; s._M_end_of_storage = s._M_start + 1;
    const char* text = "weapon trail";
    const int blocks[12] = { 2, 3, 5, 5, 9, 9, 9, 9, 17, 17, 17, 17 };
    int ok = 1, requests = 0;
    for (int i = 0; i < 12; ++i) {
        char* before = s._M_start;
        int full = s._M_finish + 1 == s._M_end_of_storage;
        s.push_back(text[i]);
        if (full) { ++requests; if (g_lastRequest != (unsigned int)(i + (i < 1 ? 1 : i))) ok = 0; }
        else if (s._M_start != before) ok = 0;
        if (g_requests != requests || s._M_finish - s._M_start != i + 1 || *s._M_finish != 0) ok = 0;
        if (memcmp(s._M_start, text, i + 1) != 0) ok = 0;
        if (s._M_end_of_storage - s._M_start != blocks[i]) ok = 0;
    }
    if (strcmp(s._M_start, text) != 0) ok = 0;
    free(s._M_start);
    printf(ok ? "00777f80_TEST PASS\n" : "00777f80_TEST FAIL\n");
    return 0;
}
