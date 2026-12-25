#include <cstdio>

// CWaterPatchMesh::OnPostRelocation() 0x00BEAA30: a mesh with a vertex buffer registers itself as that block's resource; without one it does nothing.

struct CMovableResource { void* vfptr; };

struct CEngineLandscapeMemoryManager {
    void SetVirtualBlockMovableResource(void* block, CMovableResource* resource);
};

struct CEngineLandscapeRenderer {
    char _pad[0x6b0];
    CEngineLandscapeMemoryManager* MemoryManager;
};

CEngineLandscapeRenderer* GPLandscapeRenderer;

struct CWaterPatchMesh : CMovableResource {
    char _pad04[0xc];
    void* VertexBuffer;
    void OnPostRelocation();
};

// captured call
static void* g_seenBlock;
static CMovableResource* g_seenResource;
static int g_calls;

void CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(void* block, CMovableResource* resource)
{
    g_seenBlock = block;
    g_seenResource = resource;
    ++g_calls;
}

void CWaterPatchMesh::OnPostRelocation()
{
    if (VertexBuffer)
        GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(VertexBuffer, this);
}

int main()
{
    CEngineLandscapeMemoryManager manager;
    static CEngineLandscapeRenderer renderer;
    renderer.MemoryManager = &manager;
    GPLandscapeRenderer = &renderer;

    // Case 1: a vertex buffer -> one call with (block, this)
    CWaterPatchMesh a;
    int dummy = 0x1234;
    a.VertexBuffer = &dummy;
    g_calls = 0; g_seenBlock = 0; g_seenResource = 0;
    a.OnPostRelocation();
    bool ok1 = (g_calls == 1) && (g_seenBlock == &dummy) && (g_seenResource == &a);

    // Case 2: no vertex buffer -> no call
    CWaterPatchMesh b;
    b.VertexBuffer = 0;
    g_calls = 0;
    b.OnPostRelocation();
    bool ok2 = (g_calls == 0);

    if (ok1 && ok2)
        printf("CHANGELOADINGPRIORITY_OK\n");
    else
        printf("FAIL c1=%d c2=%d\n", ok1, ok2);
    return (ok1 && ok2) ? 0 : 1;
}
