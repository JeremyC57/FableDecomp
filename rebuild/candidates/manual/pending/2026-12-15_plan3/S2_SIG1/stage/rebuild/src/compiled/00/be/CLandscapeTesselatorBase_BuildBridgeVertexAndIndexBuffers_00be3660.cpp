// CLandscapeTesselatorBase::BuildBridgeVertexAndIndexBuffers(long bridge, CMovableResource* owner) -- copy the tesselated bridge strip into landscape-memory index and vertex buffers owned by `owner` and record them (with the triangle count) in the tesselation data's slot `bridge`; false when an allocation fails
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ?BuildBridgeVertexAndIndexBuffers@CLandscapeTesselatorBase@@QAE_NJPAVCMovableResource@@@Z -> ?BuildBridgeVertexAndIndexBuffers@CLandscapeTesselatorBase@@IAE_NW4LANDSCAPE_EDGE_STRIP_SIDE@@PAVCMovableResource@@@Z (Ego_r + FableWin)
// Leaf: ?BuildBridgeVertexAndIndexBuffers@CLandscapeTesselatorBase@@IAE_NW4LANDSCAPE_EDGE_STRIP_SIDE@@PAVCMovableResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE3660, length 380 bytes, `ret 8`.
// Callees: CEngineResourceManager::GetIndexBufferUsage @ 0x00B3B060 / GetVertexBufferUsage @ 0x00B3B030 on the engine data
//   global @ 0x01436E98, CEngineLandscapeMemoryManager::AllocateIndexBuffer(CMovableResource*, long, unsigned long,
//   EIndexBufferFormat, EPrimitiveType) @ 0x00BDA360 / AllocateVertexBuffer(CMovableResource*, EVertexType, long, long,
//   unsigned long) @ 0x00BDA3D0 (the manager at +0x6B0 of the engine global @ 0x01436EA8), CIndexBuffer::Lock @ 0x00AC1FB0 /
//   Unlock @ 0x00AC1F00, CVertexBufferWin32::Lock @ 0x00AC20A0 / Unlock @ 0x00AC20B0, the tesselator's virtual slots 1
//   (vertex count), 2 (vertex data) and 3 (vertex size); memcpy intrinsic.
// Layout: Ego_r.pdb CLandscapeTesselatorBase with the retail 12-byte CArray: BridgeIndexBuffer (unsigned short) +0x04, Data
//   (CTesselationData*) +0x10 (PDB +0x14); CTesselationData bridge vertex buffers +0x2C, bridge index buffers +0x3C, bridge
//   triangle counts +0x4C. Engine-side manager names from the manifest labels.
// Shape: the managers are fetched before the argument pushes; the index copy source is the CArray's data pointer when
//   non-empty (else the array itself); each locked pointer is a named local taken before the copy source is evaluated
//   (memcpy evaluates its arguments right to left); the triangle count is size / 3.
#include <string.h>
#pragma intrinsic(memcpy)
class CMovableResource;
enum LANDSCAPE_EDGE_STRIP_SIDE;                     // MS forward enum (int-sized)
// NF149 (q4552 / q4555..q4560): the buffers are the shared retail classes (engine/CVertexBufferWin32.h, engine/CIndexBuffer.h; Ego_r.pdb +
// FableWin.pdb CVertexBufferBase::Lock / Unlock 0x00AC20A0 / 0x00AC20B0, CIndexBuffer::Lock / Unlock 0x00AC1FB0 / 0x00AC1F00) with the
// shared buffer enums; were declaration-only local CVertexBufferWin32 / CIndexBuffer models (binding ?Lock@CVertexBufferWin32@@... /
// ?Unlock@CVertexBufferWin32@@QAEXXZ for the vertex buffer).
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#include "engine/EVertexType.h"
#include "engine/EVertexBufferPool.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EPrimitiveType.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
class CEngineLandscapeMemoryManager { public:
    CIndexBuffer* AllocateIndexBuffer(CMovableResource* owner, long size, unsigned long usage, EIndexBufferFormat format, EPrimitiveType type);   // 0x00BDA360
    CVertexBufferWin32* AllocateVertexBuffer(CMovableResource* owner, EVertexType type, long count, long size, unsigned long usage);   // 0x00BDA3D0
};
class CEngineResourceManager { public:
    unsigned long GetIndexBufferUsage();           // 0x00B3B060
    unsigned long GetVertexBufferUsage();          // 0x00B3B030
};
class CEngine { public:
    unsigned char                  _pad[0x6b0];
    CEngineLandscapeMemoryManager* LandscapeMemoryManager;   // +0x6b0
};
extern CEngine*                g_pEngine_01436ea8;          // 0x01436EA8
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; } // 0x01436E98
class CTesselationData { public:
    unsigned char       _pad[0x2c];
    CVertexBufferWin32* BridgeVertexBuffers[4];    // +0x2c
    CIndexBuffer*       BridgeIndexBuffers[4];     // +0x3c
    long                BridgePolyCounts[4];       // +0x4c
};
template <class T> class CArray { public:                 // retail 12 bytes
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    const T* GetData() const { return size() > 0 ? _M_start : (const T*)this; }
};
class CLandscapeTesselatorBase {
public:
    virtual void v00();
    virtual long GetVertexCount();                 // slot 1
    virtual const void* GetVertexData();           // slot 2
    virtual long GetVertexSize();                  // slot 3
    CArray<unsigned short> BridgeIndexBuffer;      // +0x04
    CTesselationData*      Data;                   // +0x10
protected:
    bool BuildBridgeVertexAndIndexBuffers(LANDSCAPE_EDGE_STRIP_SIDE bridge, CMovableResource* owner);
};

bool CLandscapeTesselatorBase::BuildBridgeVertexAndIndexBuffers(LANDSCAPE_EDGE_STRIP_SIDE bridge, CMovableResource* owner)
{
    if (BridgeIndexBuffer.size() != 0) {
        long size = BridgeIndexBuffer.size() * sizeof(unsigned short);
        CEngineLandscapeMemoryManager* memory = g_pEngine_01436ea8->LandscapeMemoryManager;
        CIndexBuffer* indexBuffer = memory->AllocateIndexBuffer(owner, size, NEngineInternal::GPResourceManager->GetIndexBufferUsage(),
                                                                IB_FORMAT_16, PT_TRIANGLE_LIST);
        if (!indexBuffer)
            return false;
        unsigned char* indices = indexBuffer->Lock(0, 0, 0);
        memcpy(indices, BridgeIndexBuffer.GetData(), size);
        indexBuffer->Unlock();
        Data->BridgeIndexBuffers[bridge] = indexBuffer;
        Data->BridgePolyCounts[bridge] = (long)BridgeIndexBuffer.size() / 3;
    }
    if (GetVertexCount()) {
        CEngineLandscapeMemoryManager* memory = g_pEngine_01436ea8->LandscapeMemoryManager;
        CVertexBufferWin32* vertexBuffer = memory->AllocateVertexBuffer(owner, VERTEX_NULL, GetVertexCount(), GetVertexSize(),
                                                                         NEngineInternal::GPResourceManager->GetVertexBufferUsage());
        if (!vertexBuffer)
            return false;
        unsigned char* vertices = vertexBuffer->Lock(0, 0, 0);
        memcpy(vertices, GetVertexData(), GetVertexSize() * GetVertexCount());
        vertexBuffer->Unlock();
        Data->BridgeVertexBuffers[bridge] = vertexBuffer;
    }
    return true;
}