// behaviour test for 0x00B8EED0: links the row's object
#include <stdio.h>
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CVERTEXSHADER
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"

typedef CEngineOcclusionManager::COccluderFlareEntry T;
extern template CEngineOcclusionManager::COccluderFlareEntry* __fastcall std::__uninitialized_copy(CEngineOcclusionManager::COccluderFlareEntry*, CEngineOcclusionManager::COccluderFlareEntry*, CEngineOcclusionManager::COccluderFlareEntry*, const std::__false_type&);   // the row; not instantiated here
static void set(T& t, int i)
{
    t.Position.X = i + 1.0f; t.Position.Y = i + 2.0f; t.Position.Z = i + 3.0f; t.Radius = i + 4.0f;
    t.CircleSegments = i + 5; t.MaxPixelCount = i + 6; t.OccluderHandle = i + 7;
}
static bool same(const T& t, int i)
{
    return t.Position.X == i + 1.0f && t.Position.Y == i + 2.0f && t.Position.Z == i + 3.0f && t.Radius == i + 4.0f && t.CircleSegments == (unsigned long)(i + 5)
        && t.MaxPixelCount == (unsigned long)(i + 6) && t.OccluderHandle == (unsigned long)(i + 7);
}
int main()
{
    T src[3], dst[4];
    for (int i = 0; i < 3; ++i) set(src[i], i * 100);
    for (int j = 0; j < 4; ++j) set(dst[j], 5000);
    std::__false_type tag;
    bool ok = std::__uninitialized_copy(&src[0], &src[0] + 3, &dst[0], tag) == dst + 3;
    for (int k = 0; k < 3; ++k) if (!same(dst[k], k * 100) || !same(src[k], k * 100)) ok = false;
    if (!same(dst[3], 5000)) ok = false;                                                              // nothing past the end
    if (std::__uninitialized_copy(&src[0], &src[0], &dst[2], tag) != dst + 2 || !same(dst[2], 200)) ok = false;   // empty range
    if (!ok) { printf("00b8eed0_TEST FAIL\n"); return 1; }
    printf("00b8eed0_TEST PASS\n");
    return 0;
}
