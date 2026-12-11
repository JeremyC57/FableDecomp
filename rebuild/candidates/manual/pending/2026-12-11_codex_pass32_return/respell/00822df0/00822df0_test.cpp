#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CFileFormatBrush.h"
#else
#include "00822df0.cpp"
#endif
static void* expected;
static unsigned frees;
void __cdecl operator delete(void* block)
{
    assert(block == expected);
    ++frees;
    free(block);
}
int main()
{
    for (unsigned i=0; i<512; ++i) {
        COldFileFormatHeightMapCell3* p = new COldFileFormatHeightMapCell3;
        expected = p;
        CCountedPointer<COldFileFormatHeightMapCell3>::DeleteData(p);
    }
    assert(frees==512);
    puts("512 owned objects released\n00822df0_TEST PASS");
    return 0;
}
