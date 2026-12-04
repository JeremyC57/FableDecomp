#include <cstdio>
#include <new>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
typedef std::pair<unsigned long, C3DVector> SKeyedVector;
typedef SKeyedVector TElem;
static void Fill(TElem& e, int i)
{
    e.first = 100u + i; e.second.X = 1.5f * i; e.second.Y = -2.0f * i; e.second.Z = 0.25f * i;
}
static bool Check(const TElem& e, int i)
{
    return e.first == 100u + i && e.second.X == 1.5f * i && e.second.Y == -2.0f * i && e.second.Z == 0.25f * i;
}
int main()
{
    static double srcStorage[4 * sizeof(TElem) / sizeof(double) + 2];
    static double dstStorage[4 * sizeof(TElem) / sizeof(double) + 2];
    TElem* src = (TElem*)srcStorage;
    TElem* dst = (TElem*)dstStorage;
    int i;
    for (i = 0; i < 3; ++i) { new ((void*)(src + i)) TElem(); Fill(src[i], i + 1); }
    std::__false_type tag;
    TElem* end = std::__uninitialized_copy(src, src + 3, dst, tag);
    bool ok = end == dst + 3;
    for (i = 0; i < 3; ++i) if (!Check(dst[i], i + 1)) ok = false;
    if (std::__uninitialized_copy(src, src, dst + 3, tag) != dst + 3) ok = false;
    
    if (!ok) { std::printf("00768fc0_TEST FAIL\n"); return 1; }
    std::printf("00768fc0_TEST PASS\n");
    return 0;
}