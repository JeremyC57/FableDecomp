// Test the registered STLport growth member through the public vector interface.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#include "stlport/fable_containers.h"
#include <stdio.h>

class CSteeringAgent;
typedef const CSteeringAgent* Agent;
typedef std::vector<Agent> Agents;

namespace std {
template<> void vector<Agent>::_M_insert_overflow(Agent*, Agent const&, const __true_type&, unsigned int, bool);
}

static long token[48];
static Agent agent(unsigned i) { return reinterpret_cast<Agent>(token + i); }

int main() {
    unsigned cases = 0;
    for (unsigned initial = 0; initial <= 16; ++initial) {
        for (unsigned at = 0; at <= initial; ++at) {
            for (unsigned count = 1; count <= 9; ++count) {
                Agents values;
                for (unsigned i = 0; i < initial; ++i) values.push_back(agent(i));
                unsigned oldCapacity = values.capacity();
                Agent inserted = agent(17 + count);
                values.insert(values.begin() + at, count, inserted);
                if (values.size() != initial + count) return 1;
                unsigned expectedCapacity = initial + (initial > count ? initial : count);
                if (values.capacity() != (initial + count > oldCapacity ? expectedCapacity : oldCapacity)) return 2;
                for (unsigned j = 0; j < values.size(); ++j) {
                    Agent expected = j < at ? agent(j) : j < at + count ? inserted : agent(j - count);
                    if (values[j] != expected) return 3;
                }
                ++cases;
            }
        }
    }
    printf("006cd680_TEST PASS %u\n", cases);
    return 0;
}
