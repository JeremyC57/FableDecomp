#include <assert.h>
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "009a01c0.cpp"
#else
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE_BODY
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#include "fable_string.h"
#endif

#ifdef TEST_INTEGRATED
extern "C" void AppendRepeated(CBasicString<char>*,char,unsigned long);
#endif
class TestString : public CBasicString<char> {
public:
    TestString(unsigned long length, unsigned long capacity, bool fast)
    {
        PData = capacity ? new char[capacity] : 0;
        StringLength = length;
        DataLength = capacity;
        UseFastExtend = fast;
        if (PData) {
            memset(PData, 0x55, capacity);
            for (unsigned long i = 0; i < length; ++i) PData[i] = char(i * 73);
            PData[length] = 0;
        }
    }
#ifdef TEST_INTEGRATED
    void checkAppend(unsigned long count)
    {
        unsigned long original = StringLength;
        AppendRepeated(this, 'Q', count);
        assert(StringLength == original + count && DataLength >= StringLength + 1);
        for (unsigned long i = 0; i < original; ++i) assert(PData[i] == char(i * 73));
        for (unsigned long i = original; i < StringLength; ++i) assert(PData[i] == 'Q');
        assert(PData[StringLength] == 0);
    }
#endif
    void check(unsigned long request)
    {
        unsigned long oldLength = StringLength;
        unsigned long initial = DataLength;
        bool fast = UseFastExtend;
        char* old = PData;
        unsigned long minimum = ((request + 1 + 3) / 4) * 4;
        unsigned long expected = initial;
        if (minimum > initial) {
            expected = minimum;
            if (fast) {
                expected = 1;
                while (expected < minimum) expected *= 2;
            }
        }
        ExtendData(request);
        assert(StringLength == oldLength && DataLength == expected && UseFastExtend == fast);
        assert((PData == old) == (initial == expected));
        if (!PData) { assert(!expected); return; }
        for (unsigned long i = 0; i < oldLength; ++i) assert(PData[i] == char(i * 73));
        assert(PData[oldLength] == 0);
        if (expected > initial)
            for (unsigned long i = oldLength + 1; i < ((oldLength + 4) & ~3UL); ++i) assert(PData[i] == 0);
    }
};
int main()
{
    unsigned count = 0;
    for (unsigned fast = 0; fast < 2; ++fast) {
        for (unsigned length = 0; length <= 40; ++length) {
            for (unsigned extra = 0; extra < 3; ++extra) {
                unsigned capacity = ((length + 4) & ~3U) + 4 * extra;
                for (unsigned request = 0; request < 96; ++request) {
                    TestString s(length,capacity,fast != 0);
                    s.check(request);
                    s.check(request);
#ifdef TEST_INTEGRATED
                    s.checkAppend((request * 7) % 71);
#endif
                    ++count;
                }
            }
        }
        for (unsigned request = 0; request < 96; ++request) {
            TestString empty(0,0,fast != 0);
            empty.check(request);
            ++count;
        }
        TestString wrapped(0,0,fast != 0);
        wrapped.check(0xffffffffUL);
        ++count;
    }
    printf("%u cases\n009a01c0_TEST PASS\n",count);
    return 0;
}
