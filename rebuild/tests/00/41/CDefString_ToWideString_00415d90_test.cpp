// Test the linked CDefString member against its original table and string interfaces.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING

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
        CWideString result = entry.ToWideString();
        long received;
        memcpy(&received, &result, sizeof(long));
        if (observed_index != positions[i] || received != positions[i] || lookups != i + 1 || widenings != i + 1)
            return 1;
    }
    puts("00415d90_TEST PASS\n00415d90_TEST PASS");
    return 0;
}
