#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#include <stdio.h>

typedef char Element;
template<> void std::vector<Element>::resize(unsigned int);
template void std::vector<Element>::resize(unsigned int, const Element&);
template void std::vector<Element>::_M_fill_insert(Element*, unsigned int, const Element&);

int main() {
    std::vector<Element> values;
    Element expected[65];
    unsigned count = 0;
    for (unsigned step = 0; step < 330; ++step) {
        unsigned next = (step % 5 == 0) ? count : (step * 43) % 65;
        Element fill = 0;
        values.resize(next);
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
    puts("vector_00412880_TEST PASS");
    return 0;
}
