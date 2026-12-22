// behaviour test for 0x00B8E930: links the row's object
#include <stdio.h>
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CVERTEXSHADER
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"

typedef CEngineOcclusionManager::COccluderFlareEntry T;
extern template CEngineOcclusionManager::COccluderFlareEntry* __fastcall std::__uninitialized_fill_n(CEngineOcclusionManager::COccluderFlareEntry*, unsigned int, const CEngineOcclusionManager::COccluderFlareEntry&, const std::__false_type&);   // the row; not instantiated here
static bool same(const T& a, const T& b)
{
    return a.Position.X == b.Position.X && a.Position.Y == b.Position.Y && a.Position.Z == b.Position.Z && a.Radius == b.Radius && a.CircleSegments == b.CircleSegments
        && a.MaxPixelCount == b.MaxPixelCount && a.OccluderHandle == b.OccluderHandle;
}
static void set(T& t, float x, float y, float z, float r, unsigned long c, unsigned long p, unsigned long h)
{
    t.Position.X = x; t.Position.Y = y; t.Position.Z = z; t.Radius = r; t.CircleSegments = c; t.MaxPixelCount = p; t.OccluderHandle = h;
}
int main()
{
    T x, old, dst[3];
    set(x, 1.5f, 2.5f, 3.5f, 4.5f, 5, 6, 7); set(old, 9.0f, 9.0f, 9.0f, 9.0f, 9, 9, 9);
    for (int i = 0; i < 3; ++i) dst[i] = old;
    std::__false_type tag;
    bool ok = std::__uninitialized_fill_n(&dst[0], 0u, x, tag) == dst && same(dst[0], old);           // n == 0 writes nothing
    if (std::__uninitialized_fill_n(&dst[0], 2u, x, tag) != dst + 2) ok = false;
    if (!same(dst[0], x) || !same(dst[1], x) || !same(dst[2], old)) ok = false;
    if (!ok) { printf("00b8e930_TEST FAIL\n"); return 1; }
    printf("00b8e930_TEST PASS\n");
    return 0;
}
