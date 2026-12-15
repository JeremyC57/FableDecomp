// Test for 0x005BA778 std::find_if<pair<CMeshInfo, CEngineTextureMorphSet>*, CIsMeshAndMorphInfoWithIndex>: includes the row's unit,
// so it exercises the landed text.
#include <stdio.h>
// The unit calls the random-access __find_if out of line (retail 0x005BA23A / 0x005BA2A3); the test compiles the header's STLport body of it.
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include <string.h>
#include "../src/compiled/00/5b/std_find_if_005ba778.cpp"
typedef std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> Entry;
int main()
{
    static char storage[32 * sizeof(Entry)];
    memset(storage, 0, sizeof storage);
    Entry* records = (Entry*)storage;                    // raw storage: only first.Index is read by the predicate
    int ok = 1;
    for (unsigned sample = 0; sample < 8192 && ok; ++sample) {
        unsigned count = (sample / 5) % 32; long wanted = (long)((sample * 61) % 41) - 20;
        Entry* expected = records + count;
        for (unsigned i = 0; i < count; ++i) {
            long key = (long)((i * 3 + sample / 7) % 39) - 19; records[i].first.Index = key;
            if (key == wanted && expected == records + count) expected = records + i;
        }
        ok = std::find_if(records, records + count, CIsMeshAndMorphInfoWithIndex(wanted)) == expected;
    }
    puts(ok ? "005ba778_TEST PASS" : "005ba778_TEST FAIL");
    return ok ? 0 : 1;
}
