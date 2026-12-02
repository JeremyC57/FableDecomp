// Behaviour test for 0x004538EB COpinionSet::COpinionSet() (wfm4 OPIN header port): the constructor under test is the engine
// header's inline one, compiled with the row's own opt-ins and helper (pasted verbatim below), so the test exercises the real class
// (engine/CTCCreatureOpinionOfHero.h) and the real CArray<float> forwarding. The out-of-line STLport fill constructor it calls
// (vector<float>(size_type, const float&, const allocator&), retail 0x004516E7, declaration-only under
// FABLE_RETAIL_STLP_VECTOR_FILL_OUTOFLINE) is an instrumented stub that records its arguments.
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONSET_CTOR_INDEX
#define FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY

#include <new>
#include "engine/CTCCreatureOpinionOfHero.h"
#pragma optimize("s",on)

namespace {
void ReferenceOpinionSetCtor(void* where)
{
    new (where) COpinionSet;
}
}
#pragma optimize("",on)

#include <stdio.h>
#include <string.h>

namespace {
int fillCalls;
unsigned int lastCount;
float lastValue;
const void* lastThis;
}

namespace std {
template<> vector<float, allocator<float> >::vector(size_type n, const float& value, const allocator<float>& a)
    : _Vector_base<float, allocator<float> >(n, a)
{
    ++fillCalls; lastCount = n; lastValue = value; lastThis = this;
    for (size_type i = 0; i < n; ++i) this->_M_start[i] = value;
    this->_M_finish = this->_M_start + n;
}
}

int main()
{
    int fail = 0;
    // 1. a local opinion set: one fill-constructor call for five zero floats, on the set's own vector (offset 0)
    {
        COpinionSet s;
        if (fillCalls != 1) fail |= 1;
        if (lastCount != 5 || lastValue != 0.0f) fail |= 2;
        if (lastThis != static_cast<const void*>(&s.OpinionValues) || lastThis != static_cast<const void*>(&s)) fail |= 4;
        if (s.OpinionValues.size() != 5) fail |= 8;
        for (long i = 0; i < 5; ++i) if (s[i] != 0.0f) fail |= 16;
        s[3] = 0.5f;                                                   // the set owns its own buffer
        COpinionSet t;
        if (fillCalls != 2 || t[3] != 0.0f || s[3] != 0.5f) fail |= 32;
    }
    // 2. through the row's own helper (placement construction over dirty storage)
    {
        union { double align; unsigned char bytes[sizeof(COpinionSet)]; } raw;
        memset(raw.bytes, 0xCD, sizeof raw.bytes);
        ReferenceOpinionSetCtor(raw.bytes);
        COpinionSet* p = reinterpret_cast<COpinionSet*>(raw.bytes);
        if (fillCalls != 3 || lastThis != static_cast<const void*>(raw.bytes)) fail |= 64;
        if (p->OpinionValues.size() != 5) fail |= 128;
        for (long i = 0; i < 5; ++i) if ((*p)[i] != 0.0f) fail |= 256;
        p->~COpinionSet();
    }
    if (sizeof(COpinionSet) != 12) fail |= 512;                        // Ego_r.pdb: one CArray<float>, 12 bytes
    if (fail) { printf("CApprenticeSpeedTest_004538eb_TEST FAIL %d\n", fail); return 1; }
    printf("CApprenticeSpeedTest_004538eb_TEST PASS\n");
    return 0;
}
