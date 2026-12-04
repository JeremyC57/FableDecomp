// Behaviour test for the retail byte-vector range erase at 0x004676BB.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <stdlib.h>

class EraseFixture : public std::vector<bool> {
public:
    void initialise(unsigned int count, unsigned int capacity, unsigned int pattern) {
        _M_start = static_cast<bool*>(malloc(capacity * sizeof(bool)));
        _M_finish = _M_start + count;
        _M_end_of_storage._M_data = _M_start + capacity;
        for (unsigned int index = 0; index < capacity; ++index)
            _M_start[index] = ((index * 17 + pattern * 7) % 5) < 2;
    }

    const bool* storage_end() const { return _M_end_of_storage._M_data; }
};

int main() {
    unsigned int checked = 0;
    EraseFixture empty;
    if (empty.erase(empty.begin(), empty.end()) != empty.begin() || empty.end() != empty.begin()) return 1;
    ++checked;
    for (unsigned int count = 0; count <= 12; ++count) {
        for (unsigned int first = 0; first <= count; ++first) {
            for (unsigned int last = first; last <= count; ++last) {
                for (unsigned int pattern = 0; pattern < 5; ++pattern) {
                    const unsigned int capacity = count + 1 + pattern;
                    EraseFixture values;
                    values.initialise(count, capacity, pattern);
                    bool original[17];
                    bool* const data = values.begin();
                    for (unsigned int index = 0; index < capacity; ++index) original[index] = data[index];
                    bool* result = values.erase(data + first, data + last);
                    const unsigned int remaining = count - (last - first);
                    if (result != data + first || values.begin() != data || values.end() != data + remaining || values.storage_end() != data + capacity) return 2;
                    for (unsigned int index = 0; index < remaining; ++index) {
                        if (data[index] != original[index < first ? index : index + last - first]) return 3;
                    }
                    for (unsigned int index = count; index < capacity; ++index) {
                        if (data[index] != original[index]) return 4;
                    }
                    ++checked;
                }
            }
        }
    }
    printf("004676bb_TEST PASS %u cases\n", checked);
    return 0;
}
