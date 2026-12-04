// Test the linked CDefString member against its original table and string interfaces.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#include "fable_string.h"
#include "engine/CDefString.h"
static long observed_index;
static unsigned int lookups;
static unsigned int widenings;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& text) : PStringData(text.PStringData) {}
CCharString::~CCharString() {}
CWideString::CWideString() : PStringData(0) {}
CWideString::CWideString(const CWideString& text) : PStringData(text.PStringData) {}
CWideString::~CWideString() {}
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long index) const
{
    ++lookups;
    observed_index = index;
    CCharString text;
    memcpy(&text, &index, sizeof(index));
    return text;
}
CWideString CCharString::ToWideString() const
{
    ++widenings;
    CWideString wide;
    memcpy(&wide, this, sizeof(long));
    return wide;
}
int main()
{
    const long positions[] = { -1, 0, 1, 42, 32767 };
    const unsigned int count = sizeof(positions) / sizeof(positions[0]);
    for (unsigned int i = 0; i < count; ++i) {
        CDefString entry;
        memcpy(&entry, &positions[i], sizeof(long));
        CCharString result = entry.operator CCharString();
        long received;
        memcpy(&received, &result, sizeof(long));
        if (observed_index != positions[i] || received != positions[i] || lookups != i + 1 || widenings != 0)
            return 1;
    }
    puts("PASS_00415dd0\n00415dd0_TEST PASS");
    return 0;
}
