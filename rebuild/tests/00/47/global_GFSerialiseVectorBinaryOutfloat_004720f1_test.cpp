// behaviour test for 0x004720F1 GFSerialiseVectorBinaryOut<EOpinionAttitudeType>: the stream sees the element count first, then every element once, in order.
// NF566 (2026-12-01): the row is now the shared template instance on engine/CDataOutputStream.h; this test supplies a recording
// CDataOutputStream::WriteSLONG (the pass line keeps the row's registered pattern) and hands the instance a three-element STLport vector laid out by hand (start / finish / end_of_storage).
#include "fable_compiler.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/EOpinionAttitudeType.h"
#include <stdio.h>

template <class T> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);

static long g_calls, g_count, g_sum, g_elems;
void CDataOutputStream::WriteSLONG(long value) { if (g_calls++ == 0) g_count = value; else { g_sum += value; ++g_elems; } }

struct VectorWords { EOpinionAttitudeType* start; EOpinionAttitudeType* finish; EOpinionAttitudeType* end_of_storage; };

int main(void)
{
    EOpinionAttitudeType data[3];
    data[0] = (EOpinionAttitudeType)10; data[1] = (EOpinionAttitudeType)20; data[2] = (EOpinionAttitudeType)30;
    VectorWords words = { &data[0], &data[3], &data[3] };
    void* stream_storage[4] = { 0, 0, 0, 0 };
    GFSerialiseVectorBinaryOut<EOpinionAttitudeType>(*(CDataOutputStream*)stream_storage, *(std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >*)&words);
    if (g_count == 3 && g_elems == 3 && g_sum == 60)
        printf("GFSERIALISE_VECTOR_FLOAT_TEST PASS\n");
    else
        printf("FAIL count=%ld elems=%ld sum=%ld\n", g_count, g_elems, g_sum);
    return 0;
}
