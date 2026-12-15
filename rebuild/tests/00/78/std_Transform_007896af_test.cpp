#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include "007896af.cpp"
#define RunTransform std::transform
static Output* activeOutput;
static unsigned reads, writes, errors;
static const CThing* received[16];
static union { unsigned long alignment; unsigned char bytes[sizeof(Entry) * 8]; } inputs;
static union { unsigned long alignment; unsigned char bytes[sizeof(CThing) * 4]; } objects;
static Entry* entries = reinterpret_cast<Entry*>(inputs.bytes);
static CThing* things = reinterpret_cast<CThing*>(objects.bytes);
static const CThing* expected[8];
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    for (unsigned i = 0; i != 8; ++i) {
        if (this == &entries[i].first) {
            ++reads;
            return const_cast<CThing*>(expected[i]);
        }
    }
    ++errors;
    return 0;
}
// Observe each result at the output-iterator boundary of std::transform.
template<> Inserter& Inserter::operator=(const CThing* const& value) {
    if (container != activeOutput || writes >= 16) ++errors;
    else received[writes++] = value;
    return *this;
}
int __cdecl main() {
    Output out;
    activeOutput = &out;
    for (unsigned offset = 0; offset <= 8; ++offset) {
        for (unsigned n = 0; n <= 8 - offset; ++n) {
            for (unsigned i = 0; i < 8; ++i) expected[i] = i % 3 ? things + i % 4 : 0;
            reads = writes = 0;
            Inserter returned = RunTransform(entries + offset, entries + offset + n,
                std::back_inserter(out), CGetThingFromIntelligentPointer());
            if (writes != n || reads != n) ++errors;
            for (unsigned j = 0; j < n; ++j) if (received[j] != expected[offset + j]) ++errors;
            *returned = things + 3;
            if (writes != n + 1 || received[n] != things + 3) ++errors;
        }
    }
    printf("007896af_TEST %s\n", errors ? "FAIL" : "PASS");
    return errors != 0;
}
