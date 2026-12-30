// Leaf: ?LoadSea@CEngineWaterRenderer@@QAEXAAVCMemoryDataInputStream@@@Z
// CEngineWaterRenderer::LoadSea(CMemoryDataInputStream* stream) -- build the sea background buffers from a stream through a stack CWaterSeaGenerator: vertex buffer, vertex count, index buffer and a local poly count come back from LoadSea, the poly count less two is kept (strip -> triangle count) and HaveBackgroundSea is raised
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6D420, length 91 bytes (the oracle row carries 5 bytes of int3 padding).
// Callees: CWaterSeaGenerator::CWaterSeaGenerator @ 0x00BE9140 (4-byte object at [esp+8], an empty constructor returning `this`),
// CWaterSeaGenerator::LoadSea(stream, CVertexBufferWin32*, long* vertexCount, CIndexBuffer*, long* polyCount) @ 0x00BE91E0,
// CWaterSeaGenerator::~CWaterSeaGenerator @ 0x00BE9150 (empty). The `long polyCount = 0` store is scheduled after the argument pushes
// (`mov dword ptr [esp+18h],0`), the result is read back, decremented by two (`add edx,-2`) and stored before the flag byte. The engine
// header's HaveBackgroundSea (+0x2aa, Ego PDB) sits at +0x276 in retail (12-byte CArrays), so the retail layout is modelled locally.
// Naming (NF491 sr491): self ?LoadSea@CEngineWaterRenderer@@QAEXPAVCMemoryDataInputStream@@@Z -> ?LoadSea@CEngineWaterRenderer@@QAEXAAVCMemoryDataInputStream@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#include "engine/CIndexBuffer.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CWaterSeaGenerator.h"

class CEngineWaterRenderer { public:
    unsigned char               _pad0[0x68];
    CIndexBuffer                SeaBackgroundIndexBuffer;     // +0x68
    CVertexBufferWin32          SeaBackgroundVertexBuffer;    // +0x7c
    long                        SeaBackgroundVertexCount;     // +0xb0
    long                        SeaBackgroundPolyCount;       // +0xb4
    unsigned char               _pad1[0x276 - 0xb8];
    bool                        HaveBackgroundSea;            // +0x276
    void LoadSea(CMemoryDataInputStream& stream);
};

void CEngineWaterRenderer::LoadSea(CMemoryDataInputStream& stream)
{
    CWaterSeaGenerator generator;
    long polyCount = 0;
    generator.LoadSea(stream, SeaBackgroundVertexBuffer, SeaBackgroundVertexCount, SeaBackgroundIndexBuffer, polyCount);
    SeaBackgroundPolyCount = polyCount - 2;
    HaveBackgroundSea = true;
}