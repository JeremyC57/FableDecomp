// Test for 0x005BA765 std::find_if<CMeshInfo*, CIsMeshInfoWithIndex>: includes the row's unit, so it exercises the landed text.
#include <stdio.h>
// The unit calls the random-access __find_if out of line (retail 0x005BA23A / 0x005BA2A3); the test compiles the header's STLport body of it.
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "../src/compiled/00/5b/std_find_if_005ba765.cpp"
int main()
{
    typedef NGraphicAppearance::CMeshInfo Record;
    Record records[32];
    int ok = sizeof(Record) == 12;
    for (unsigned sample = 0; sample < 8192 && ok; ++sample) {
        unsigned count = (sample / 5) % 32; long wanted = (long)((sample * 61) % 41) - 20;
        Record* expected = records + count;
        for (unsigned i = 0; i < count; ++i) {
            long key = (long)((i * 3 + sample / 7) % 39) - 19; records[i].Index = key;
            if (key == wanted && expected == records + count) expected = records + i;
        }
        ok = std::find_if(records, records + count, CIsMeshInfoWithIndex(wanted)) == expected;
    }
    puts(ok ? "005ba765_TEST PASS" : "005ba765_TEST FAIL");
    return ok ? 0 : 1;
}
