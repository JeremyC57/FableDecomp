#include <stdio.h>
#include <stdlib.h>
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"

class CScriptThing {
public:
    unsigned long a, b, c;
    static int copies, live;
    CScriptThing(unsigned long x) : a(x), b(x + 1), c(x + 2) { ++live; }
    CScriptThing(const CScriptThing& value) : a(value.a), b(value.b), c(value.c) { ++live; ++copies; }
    ~CScriptThing() { --live; }
};
int CScriptThing::copies = 0;
int CScriptThing::live = 0;
int main() {
    CScriptThing value(9);
    unsigned long storage[15];
    for (int i = 0; i < 15; ++i) storage[i] = 0x76543210;
    CScriptThing* start = reinterpret_cast<CScriptThing*>(storage + 3);
    if (std::uninitialized_fill_n(start, 0u, value) != start || CScriptThing::copies) return 1;
    CScriptThing* end = std::uninitialized_fill_n(start, 3u, value);
    if (end != start + 3 || CScriptThing::copies != 3 || CScriptThing::live != 4) return 2;
    for (int j = 0; j != 3; ++j) {
        if (start[j].a != 9 || start[j].b != 10 || start[j].c != 11) return 3;
        start[j].~CScriptThing();
    }
    for (int k = 0; k != 3; ++k)
        if (storage[k] != 0x76543210 || storage[k + 12] != 0x76543210) return 4;
    if (CScriptThing::live != 1) return 5;
    puts("00d34d10_TEST PASS");
    return 0;
}
