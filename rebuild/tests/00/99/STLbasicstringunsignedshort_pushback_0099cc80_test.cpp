// Behaviour test for 0x0099CC80 std::basic_string<unsigned short>::push_back(c), linked with the row's object (the test only declares the function and
// defines the three it calls): the length check (_M_throw_length_error does not come back), reserve(size + max(size, 1)) when the string is full, the fill
// of no characters behind the end, the new end mark, the character over the old one, and the end moved by one.
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[32]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 31) { g_log[n] = c; g_log[n + 1] = 0; } }
namespace std {
template <class T> class allocator; template <class T> class char_traits;
template <class T, class A> class _String_base { public: T* _M_start; T* _M_finish; T* _M_end_of_storage; void _M_throw_length_error() const; };
template <class T, class Traits = char_traits<T>, class A = allocator<T> > class basic_string : public _String_base<T, A> { public: void reserve(unsigned int n); void push_back(T c); };
template <class It, class Size, class T> It __fastcall uninitialized_fill_n(It first, Size n, const T& x);
}
typedef std::basic_string<unsigned short> WideString;
static jmp_buf g_jump; static const void* g_this = 0; static unsigned int g_reserved = 0; static unsigned short* g_first = 0; static unsigned int g_n = 9; static unsigned short g_value = 0;
static unsigned short g_new[64]; static unsigned short g_endAtFill = 0;
template <> void std::_String_base<unsigned short, std::allocator<unsigned short> >::_M_throw_length_error() const { Log('E'); g_this = this; longjmp(g_jump, 1); }   // 0x0099C550
template <> void std::basic_string<unsigned short>::reserve(unsigned int n)                                                              // 0x0099C990
{
    Log('R'); g_this = this; g_reserved = n; unsigned int size = (unsigned int)(_M_finish - _M_start);
    for (unsigned int i = 0; i < 64; ++i) g_new[i] = i < size ? _M_start[i] : (unsigned short)0xCDCD;
    g_new[size] = 0; _M_start = g_new; _M_finish = g_new + size; _M_end_of_storage = g_new + n + 1;
}
template <> unsigned short* __fastcall std::uninitialized_fill_n(unsigned short* first, unsigned int n, const unsigned short& x)              // 0x005123A0
{
    Log('F'); g_first = first; g_n = n; g_value = x; g_endAtFill = first[-1];
    return first + n;
}
static WideString s; static unsigned short g_old[16];
static void Set(int size, int capacity)
{
    int i; g_log[0] = 0; g_reserved = 0; g_n = 9; g_first = 0;
    for (i = 0; i < 16; ++i) g_old[i] = (unsigned short)(i < size ? 0x100 + i : 0xCDCD);
    g_old[size] = 0; s._M_start = g_old; s._M_finish = g_old + size; s._M_end_of_storage = g_old + capacity + 1;
}
int main()
{
    int size, i;
    for (size = 0; size < 6; ++size) {                          // room is left, the last time for exactly one character
        Set(size, 6); s.push_back(0xABCD);
        CHECK(strcmp(g_log, "F") == 0 && g_first == g_old + size + 1 && g_n == 0 && g_value == 0xABCD && g_endAtFill == 0);
        CHECK(s._M_start == g_old && s._M_finish == g_old + size + 1 && s._M_end_of_storage == g_old + 7 && g_old[size] == 0xABCD && g_old[size + 1] == 0 && g_old[size + 2] == 0xCDCD);
        for (i = 0; i < size; ++i) CHECK(g_old[i] == 0x100 + i);
    }
    for (size = 0; size < 6; ++size) {                          // full: twice the size, one for an empty string
        Set(size, size); s.push_back(0x20AC);
        CHECK(strcmp(g_log, "RF") == 0 && g_this == &s && g_reserved == (unsigned int)(size == 0 ? 1 : 2 * size) && g_first == g_new + size + 1 && g_n == 0 && g_value == 0x20AC);
        CHECK(s._M_start == g_new && s._M_finish == g_new + size + 1 && g_new[size] == 0x20AC && g_new[size + 1] == 0 && g_new[size + 2] == 0xCDCD && g_old[size] == 0);
        for (i = 0; i < size; ++i) CHECK(g_new[i] == 0x100 + i);
    }
    Set(0, 6); s._M_finish = g_old; s._M_start = g_old + 1; s._M_end_of_storage = g_old + 9;     // a size beyond the greatest (-1): the length error, and nothing after it
    if (setjmp(g_jump) == 0) { s.push_back(1); CHECK(!"came back"); }
    CHECK(strcmp(g_log, "E") == 0 && g_this == &s && s._M_finish == g_old && s._M_start == g_old + 1 && g_old[0] == 0 && g_old[1] == 0xCDCD);
    printf("0099cc80_TEST PASS\n");
    return 0;
}
