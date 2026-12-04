#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include <stdio.h>

typedef unsigned short Element;
template<> void std::vector<Element>::resize(unsigned int, const Element&);
template void std::vector<Element>::_M_fill_insert(Element*, unsigned int, const Element&);

int main() {
    std::vector<Element> values;
    Element expected[65];
    unsigned count = 0;
    for (unsigned step = 0; step < 330; ++step) {
        unsigned next = (step % 5 == 0) ? count : (step * 43) % 65;
        Element fill = static_cast<Element>(step * 107 + 17);
        values.resize(next, fill);
        for (unsigned i = count; i < next; ++i) expected[i] = fill;
        if (values.size() != next) return 1;
        for (unsigned j = 0; j < next; ++j) {
            if (values[j] != expected[j]) return 2;
        }
        if (next) {
            unsigned index = step % next;
            values[index] = expected[index] = static_cast<Element>(step * 19);
        }
        count = next;
    }
    puts("00517900_TEST PASS");
    return 0;
}
