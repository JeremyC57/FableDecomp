#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <wchar.h>
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#include "fable_string.h"

long CWideString::NoStrings = 0;

#ifndef FABLE_TEST_NATIVE_WIDE
#include "stlport/fable_string_bodies.h"
namespace std {
template void basic_string<wchar_t>::_M_range_initialize<const wchar_t*>(
    const wchar_t*, const wchar_t*, const forward_iterator_tag&);
}
inline CWideString::CWideString(const wchar_t* text) : PStringData(0)
{
    ++NoStrings;
    SetString(text);
}
#endif

class InputString : public CWideString {
public:
    explicit InputString(const wchar_t* text) : CWideString(text) {}
    const CWideStringData* DataBlock() const { return PStringData; }
    static long Count() { return NoStrings; }
};

int main()
{
    for (unsigned i = 0; i < 8192; ++i) {
        wchar_t start[34], suffix[33], expected[70];
        unsigned leftLength = i % 34;
        unsigned rightLength = (i / 34) % 33;
        for (unsigned j = 0; j < leftLength; ++j)
            start[j] = static_cast<wchar_t>(0x411 + (j + i) % 29);
        for (unsigned k = 0; k < rightLength; ++k)
            suffix[k] = static_cast<wchar_t>(0x541 + (k + i) % 43);
        start[leftLength] = suffix[rightLength] = 0;
        {
            InputString left(start);
            const CWideStringData* original = left.DataBlock();
            const wchar_t* right = suffix;
            if (i % 3 == 0 && leftLength)
                right = left.GetAsCharArray() + i % (leftLength + 1);
            if (i % 5 == 0 && !leftLength)
                right = 0;
            wcscpy(expected, start);
            if (right)
                wcscat(expected, right);
            assert(InputString::Count() == 1);
            {
                CWideString result = left + right;
                assert(InputString::Count() == 2);
                assert(!wcscmp(result.GetAsCharArray(), expected));
                assert(!wcscmp(left.GetAsCharArray(), start));
                assert(left.DataBlock() == original);
                if (original)
                    assert(original->NoRefs == 1);
                if (leftLength)
                    assert(result.GetAsCharArray() != left.GetAsCharArray());
            }
            assert(InputString::Count() == 1);
            if (original)
                assert(original->NoRefs == 1);
        }
        assert(InputString::Count() == 0);
    }
    puts("0099bf30_TEST PASS 8192 UTF-16 concat, alias, ownership and teardown cases");
    return 0;
}
