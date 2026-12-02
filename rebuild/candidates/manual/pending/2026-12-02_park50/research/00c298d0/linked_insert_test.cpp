#include <stdio.h>
#include <stdlib.h>
#include <stdexcept>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/CHandleBasedMemoryPool_012b4098.h"

typedef CHandleBasedMemoryPool_012b4098::CHandleInfo Handle;
typedef std::vector<Handle> Handles;
Handle::CHandleInfo() : NextUnusedHandle(-1) {}

// This fixture links to the production instantiation emitted by the original VC7.1 vector.
extern template void Handles::_Insert_n(Handles::iterator, unsigned int, const Handle&);

static void require(bool ok) { if (!ok) abort(); }

int main()
{
    unsigned int cases = 0;
    for (unsigned int size = 0; size <= 8; ++size) {
        for (unsigned int capacity = size; capacity <= size + 7; ++capacity) {
            for (unsigned int where = 0; where <= size; ++where) {
                for (unsigned int count = 0; count <= 6; ++count) {
                    for (int alias = -1; alias < static_cast<int>(size); ++alias) {
                        Handles values;
                        values.reserve(capacity);
                        for (unsigned int i = 0; i < size; ++i) {
                            Handle value;
                            value.NextUnusedHandle = 100 + i;
                            values.push_back(value);
                        }
                        Handle distinct;
                        distinct.NextUnusedHandle = 42;
                        const Handle& value = alias < 0 ? distinct : values[alias];
                        const long expected = value.NextUnusedHandle;
                        values.insert(values.begin() + where, count, value);
                        require(values.size() == size + count);
                        for (unsigned int j = 0; j < size + count; ++j) {
                            const long wanted = j < where ? 100 + j : j < where + count ? expected : 100 + j - count;
                            require(values[j].NextUnusedHandle == wanted);
                        }
                        ++cases;
                    }
                }
            }
        }
    }
    printf("00c298d0_TEST PASS (%u insertion and alias cases)\n", cases);
}
