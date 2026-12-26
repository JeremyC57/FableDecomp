// CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats 0x00B98DE0: mesh (+0x50), stats, index and flags go to the static CEngineInternalPrimitiveMeshBase::CollectStats
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#include <stdio.h>
#include <string.h>
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CEngineInternalPrimitiveMeshBase.h"

typedef std::map<unsigned long, unsigned long> CStats;
static const void* g_mesh;
static const void* g_stats;
static int g_index;
static unsigned long g_flags;

void FABLE_FASTCALL CEngineInternalPrimitiveMeshBase::CollectStats(const C3DMeshInfo& mesh_info, CStats& stats, EEnginePrimitiveStatIndex stat_index, unsigned long flags)
{
    g_mesh = &mesh_info; g_stats = &stats; g_index = (int)stat_index; g_flags = flags;
}

int main()
{
    static unsigned char primitive[sizeof(CEngineInternalPrimitiveRepeatedStaticMesh)], mesh[16], stats[64];
    void* m = mesh;
    memcpy(primitive + 0x50, &m, sizeof(m));
    ((const CEngineInternalPrimitiveRepeatedStaticMesh*)primitive)->CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats(
        *(CStats*)stats, (EEnginePrimitiveStatIndex)7, 0xABCD);
    bool ok = g_mesh == mesh && g_stats == stats && g_index == 7 && g_flags == 0xABCD;
    if (ok) { printf("COLLECTSTATS_FWD_OK\n"); return 0; }
    printf("FAIL idx=%d flags=%lx\n", g_index, g_flags);
    return 1;
}
