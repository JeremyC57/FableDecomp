// Test for 0x007C8130 std::__find<CThingGameObject**, CThingGameObject*>: links the row object (the shared header without the
//   NOINLINE_BODY arm declares __find only, so the call below resolves to the row's instantiation).
// Every range length 0..11, the value at every position (first match wins over a later duplicate), and the value absent (returns last).
#include <cstdio>
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThingGameObject;
int main()
{
    char storage[16];
    CThingGameObject* things[12];
    for (int i = 0; i < 12; ++i) things[i] = (CThingGameObject*)&storage[i];
    CThingGameObject* absent = (CThingGameObject*)&storage[15];
    int ok = 1, cases = 0;
    for (int n = 0; n <= 12; ++n) {
        CThingGameObject** first = things;
        CThingGameObject** last = things + n;
        if (std::__find(first, last, absent, std::random_access_iterator_tag()) != last) ok = 0;
        ++cases;
        for (int k = 0; k < n; ++k) {
            CThingGameObject* v = things[k];
            if (std::__find(first, last, v, std::random_access_iterator_tag()) != first + k) ok = 0;
            ++cases;
            if (k + 1 < n) {   // a duplicate after position k: the first one is found
                CThingGameObject* keep = things[n - 1]; things[n - 1] = v;
                if (std::__find(first, last, v, std::random_access_iterator_tag()) != first + k) ok = 0;
                things[n - 1] = keep; ++cases;
            }
        }
    }
    std::printf(ok ? "007c8130_TEST PASS (%d cases)\n" : "007c8130_TEST FAIL (%d cases)\n", cases);
    return ok ? 0 : 1;
}
