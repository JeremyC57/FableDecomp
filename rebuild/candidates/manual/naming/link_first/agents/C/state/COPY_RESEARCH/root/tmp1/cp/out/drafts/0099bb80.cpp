// CWideString::SprintfDynamic(const unsigned short* format, ...) -- format into a wide buffer sized from the format length (+0x1000) and assign the result to this string
// Inline-budget: /d2inlT200 expands the real string assignment and cleanup, which plain /O2 leaves called.
// Leaf: ?SprintfDynamic@CWideString@@QAAXPBGZZ
// Retail: 0x0099bb80, 197 bytes, variadic cdecl member; explicit this on the stack.
// Flags: /Gr /d2inlT200
// Unit switch: /Gr -- the free STLport helpers of the vector copies take their arguments in ecx / edx (0x0050E500, 0x005123A0). This function is the same without it.
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22   // the empty-range test in vector<unsigned short>::_M_fill_insert 0x005149F0
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SPRINTFDYNAMIC
#define FABLE_RETAIL_STLP_VECTOR
#include <stdarg.h>
#include <wchar.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
// Declared only: the vector's fill insert 0x005149F0 calls both helpers with the arguments in ecx / edx (/Gr); /d2inlT200 would expand them there.
namespace std {
template<> unsigned short* uninitialized_fill_n(unsigned short* first, unsigned int n, const unsigned short& x);          // 0x005123A0
template<> void fill(unsigned short* first, unsigned short* last, const unsigned short& x);                               // 0x0050E500
}
inline const CWideString& CWideString::operator=(const wchar_t* text)
{
    UnassignString();
    if (text != 0 && *text != 0)
        PStringData = AllocStringData(text, -1);
    return *this;
}
void CWideString::SprintfDynamic(const wchar_t* format, ...)
{
    std::vector<unsigned short> buffer;
    const unsigned int& length = wcslen(format);
    int size = length + 0x1000;
    buffer.resize(size);
    va_list args;
    va_start(args, format);
    int count = _vsnwprintf(&buffer[0], size - 1, format, args);
    buffer[size - 1] = 0;
    if (count <= size)
        *this = &buffer[0];
    va_end(args);
}