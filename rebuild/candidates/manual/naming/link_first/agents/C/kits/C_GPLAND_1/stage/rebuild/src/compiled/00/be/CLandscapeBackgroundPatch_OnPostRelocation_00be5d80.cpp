// Leaf: ?OnPostRelocation@CLandscapeBackgroundPatch@@UAEXXZ
// CLandscapeBackgroundPatch::OnPostRelocation() -- after the patch moved in landscape memory, re-register it as the handler of every resource block it owns and refresh its z-sorter registration
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE5D80, length 206 bytes (`ret`, virtual slot 7).
// Callees: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (renderer 0x01436EA8 -> +0x6B0),
// CPatchTesselationEdgeStrip::SetMovableResourceHandler(CMovableResource*) @ 0x00BFC510,
// CEngineLandscapeRenderer::OnRegistedZSortingPatchRelocation(long, CLandscapeBackgroundPatch*) @ 0x00B67780.
// Layout: engine/CLandscapeBackgroundPatch.h offsets (they agree with retail), modelled locally with the same member names because the
// generated header's `void* __vftable` cannot carry the CMovableResource virtuals (same choice as the landed dtor 0x00BE6090).
// Shape: the memory manager is read once into a local (ebp); the four-iteration loop over the bridge buffers and edge strips runs on a
// down-counter in the `push ecx` frame word with the buffer/strip pointers stepped in edi/ebx; the renderer is re-read for the last call.
class CTexture;
class CIndexBuffer;
class CVertexBufferWin32;
class CSubPatchTreeLODLockElement;
class CEngineWaterBackgroundSubPatch;
class CLandscapeBackgroundTreeNode;
class CLandscapeBackgroundPatch;
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
class CEngineLandscapeRenderer { public:
    unsigned char                  _pad[0x6b0];
    CEngineLandscapeMemoryManager* MemoryManager;            // +0x6b0
    void OnRegistedZSortingPatchRelocation(long handle, CLandscapeBackgroundPatch* patch);   // 0x00B67780
};
namespace NEngineInternal { extern CEngineLandscapeRenderer* GPLandscapeRenderer; }   // 0x01436EA8 (Ego_r / FableWin / Ego_d PDB spelling)
class CPatchTesselationEdgeStrip { public:                         // 0x2c bytes
    unsigned char _body[0x2c];
    void SetMovableResourceHandler(CMovableResource* handler);   // 0x00BFC510
};
class CLandscapeBackgroundPatch : public CMovableResource { public:
    CLandscapeBackgroundTreeNode*   Parent;                  // +0x04
    CPatchTesselationEdgeStrip      EdgeStrips[4];           // +0x08
    CTexture*                       Texture;                 // +0xb8
    CIndexBuffer*                   IndexBuffer;             // +0xbc
    CVertexBufferWin32*             VertexBuffer;            // +0xc0
    CIndexBuffer*                   BridgeIndexBuffers[4];   // +0xc4
    CVertexBufferWin32*             BridgeVertexBuffers[4];  // +0xd4
    unsigned short                  BridgePolyCount[4];      // +0xe4
    CSubPatchTreeLODLockElement*    UVLockTreeU;             // +0xec
    CSubPatchTreeLODLockElement*    UVLockTreeV;             // +0xf0
    CEngineWaterBackgroundSubPatch* WaterSubPatch;           // +0xf4
    float                           MinZ;                    // +0xf8
    float                           MaxZ;                    // +0xfc
    long                            ZSorterHandle;           // +0x100
    unsigned short                  VertexCount;             // +0x104
    unsigned short                  PolyCountIncDegenerates; // +0x106
    unsigned short                  TextureWidthNeeded;      // +0x108
    unsigned short                  TextureHeightNeeded;     // +0x10a
    unsigned short                  MapX;                    // +0x10c
    unsigned short                  MapY;                    // +0x10e
    unsigned short                  Width;                   // +0x110
    unsigned short                  Height;                  // +0x112
    unsigned short                  LockedGridSpacingX;      // +0x114
    unsigned short                  LockedGridSpacingY;      // +0x116
    unsigned char                   LODBand;                 // +0x118
    bool                            SharedIndexBuffer;       // +0x119
    bool                            WaterOnlyPatch;          // +0x11a
    bool                            IsDefaultSection;        // +0x11b
    virtual void OnPostRelocation();
};

void CLandscapeBackgroundPatch::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* memory = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    if (WaterSubPatch)
        memory->SetVirtualBlockMovableResource(WaterSubPatch, this);
    for (long i = 0; i < 4; ++i) {
        if (BridgeIndexBuffers[i])
            memory->SetVirtualBlockMovableResource(BridgeIndexBuffers[i], this);
        if (BridgeVertexBuffers[i])
            memory->SetVirtualBlockMovableResource(BridgeVertexBuffers[i], this);
        EdgeStrips[i].SetMovableResourceHandler(this);
    }
    if (Texture)
        memory->SetVirtualBlockMovableResource(Texture, this);
    if (IndexBuffer && !SharedIndexBuffer)
        memory->SetVirtualBlockMovableResource(IndexBuffer, this);
    if (VertexBuffer)
        memory->SetVirtualBlockMovableResource(VertexBuffer, this);
    if (ZSorterHandle >= 0)
        NEngineInternal::GPLandscapeRenderer->OnRegistedZSortingPatchRelocation(ZSorterHandle, this);
}