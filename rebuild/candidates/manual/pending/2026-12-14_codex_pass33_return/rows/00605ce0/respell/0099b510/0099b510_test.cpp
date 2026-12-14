#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <wchar.h>
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"

namespace std {
template void basic_string<wchar_t>::_M_range_initialize<const wchar_t*>(
    const wchar_t*, const wchar_t*, const forward_iterator_tag&);
}

long CWideString::NoStrings = 0;

inline CWideString::CWideString() : PStringData(0) { ++NoStrings; }

class ObservedString : public CWideString {
public:
    ObservedString() : CWideString() {}
    void Take(CWideStringData* data) { PStringData = data; }
    static long Count() { return NoStrings; }
};

int main()
{
    for (unsigned i = 0; i < 8192; ++i) {
        wchar_t text[33];
        unsigned length = i % 33;
        for (unsigned j = 0; j < length; ++j)
            text[j] = static_cast<wchar_t>(0x330 + (j + i) % 97);
        text[length] = 0;
        const unsigned references = i % 5;
        CWideStringData* data = references ? new CWideStringData(text) : 0;
        if (data)
            data->NoRefs = references;
        {
            ObservedString owner;
            owner.Take(data);
            assert(ObservedString::Count() == 1);
            {
                ObservedString shared;
                if (data) {
                    ++data->NoRefs;
                    shared.Take(data);
                }
                assert(ObservedString::Count() == 2);
            }
            assert(ObservedString::Count() == 1);
            if (data) {
                assert(data->NoRefs == references);
                assert(!wcscmp(data->PeekStringData(), text));
            }
        }
        assert(ObservedString::Count() == 0);
        if (references > 1) {
            assert(data->NoRefs == static_cast<long>(references - 1));
            assert(!wcscmp(data->PeekStringData(), text));
            delete data;
        }
    }
    puts("0099b510_TEST PASS 8192 shared, unique and null lifetime cases");
    return 0;
}
