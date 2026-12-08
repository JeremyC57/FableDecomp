#include <stdio.h>
#include <stdlib.h>
#include <stdexcept>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

typedef PKCHandleBasedMemoryPool::CHandleInfo Handle;
typedef std::vector<Handle> Handles;
Handle::CHandleInfo() : NextUnusedHandle(-1) {}

// Self-contained like the landed 0x00C28DC0 test: insert() instantiates the same _Insert_n from the same genuine VS .NET 2003
// <vector> the row instantiates (the harness builds tests with the static runtime, so linking the /MD row object clashes).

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