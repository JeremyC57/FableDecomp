#ifndef FABLE_ENGINE_CTESSELATIONDATA_H
#define FABLE_ENGINE_CTESSELATIONDATA_H
// Retail layout (hand-written, chunk 785): RTTI .?AVCTesselationData@@ : CBaseClass (ghidra_out/rtti_bases.tsv), vtable 0x012A800C
// (slot 0 scalar deleting dtor 0x00BE8D20). Members from Ego_r.pdb (struct_layouts_egor.tsv, sizeof 0x5C, no containers, so the
// retail offsets are the donor's): PatchWorldX +0x04, PatchWorldY +0x08, Width +0x0C, Height +0x10, EngineMap +0x14, IndexBuffer
// +0x18, EdgeStrips[4] +0x1C (CLandscapeTesselatorBase::TesselatePatch 0x00BE3910 walks +0x1C..+0x28), BridgeVertexBuffers[4]
// +0x2C, BridgeIndexBuffers[4] +0x3C, BridgePolyCount[4] +0x4C. The water tesselators 0x00BE4660 / 0x00BE4FE0 read Width +0x0C /
// Height +0x10 / EngineMap +0x14 through the inline Peek accessors (Ego_r.pdb ?PeekWidth@CTesselationData@@QAEJXZ,
// ?PeekHeight@..QAEJXZ, ?PeekEngineMap@..QAEPBVCEngineMap@@XZ; no out-of-line copy in retail). Other members are declared only.
#include "rebuild_abi.h"
#include "engine/CBaseClass.h"
class CEngineMap;
class CIndexBuffer;
class CVertexBufferWin32;
class CPatchTesselationEdgeStrip;
class CTesselationData : public CBaseClass {
public:
    CTesselationData(const CEngineMap* map, long world_x, long world_y, unsigned short width, unsigned short height);
    virtual ~CTesselationData();
    long PeekWorldX() { return PatchWorldX; }
    long PeekWorldY() { return PatchWorldY; }
    long PeekWidth() { return Width; }
    long PeekHeight() { return Height; }
    const CEngineMap* PeekEngineMap() { return EngineMap; }
#ifdef FABLE_RETAIL_CTESSELATIONDATA_BUFFER_ACCESSORS
    // Retail opt-in (row 0x00BE37E0 CLandscapeTesselatorBase::TesselateEdgeGeneric): FableWin.pdb ?GetIndexBuffer@CTesselationData@@QAEPAVCIndexBuffer@@XZ
    // (0x02CBC8D0), ?GetBridgeIndexBuffer@..@QAEPAVCIndexBuffer@@K@Z (0x02CBCA20), ?SetBridgeIndexBuffer@..@QAEXKPAVCIndexBuffer@@@Z (0x02CBC2E0),
    // ?GetBridgeVertexBuffer@..@QAEPAVCVertexBufferWin32@@K@Z (0x02CBC8F0), ?SetBridgeVertexBuffer@..@QAEXKPAVCVertexBufferWin32@@@Z (0x02CBC410).
    // Inline in retail (no out-of-line copy; 0x00BE37F0 / 0x00BE380F / 0x00BE3816 / 0x00BE3833 / 0x00BE388C read the members in place);
    // FableWin's `index < 4` asserts are compiled out in retail.
    CIndexBuffer* GetIndexBuffer() { return IndexBuffer; }
    CIndexBuffer* GetBridgeIndexBuffer(unsigned long index) { return BridgeIndexBuffers[index]; }
    void SetBridgeIndexBuffer(unsigned long index, CIndexBuffer* buffer) { BridgeIndexBuffers[index] = buffer; }
    CVertexBufferWin32* GetBridgeVertexBuffer(unsigned long index) { return BridgeVertexBuffers[index]; }
    void SetBridgeVertexBuffer(unsigned long index, CVertexBufferWin32* buffer) { BridgeVertexBuffers[index] = buffer; }
#endif
#ifdef FABLE_RETAIL_CTESSELATIONDATA_POLYCOUNT_ACCESSORS
    // Opt-in (row 0x00BFD290): ?SetIndexBuffer@CTesselationData@@QAEXPAVCIndexBuffer@@@Z, ?GetBridgePolyCount@..@QAEJK@Z and
    // ?SetBridgePolyCount@..@QAEXKJ@Z (FableWin.pdb and Ego_d.pdb), inline in retail. No layout change.
    void SetIndexBuffer(CIndexBuffer* buffer) { IndexBuffer = buffer; }
    long GetBridgePolyCount(unsigned long index) { return BridgePolyCount[index]; }
    void SetBridgePolyCount(unsigned long index, long count) { BridgePolyCount[index] = count; }
#endif
#ifdef FABLE_RETAIL_CTESSELATIONDATA_GETEDGESTRIP
    // Opt-in (PLAN5 agent A, P4A_C7I; row 0x00BE3910): FableWin.pdb ?GetEdgeStrip@CTesselationData@@QAEPAVCPatchTesselationEdgeStrip@@K@Z
    CPatchTesselationEdgeStrip* GetEdgeStrip(unsigned long index) { return EdgeStrips[index]; }
#endif
private:
    long                        PatchWorldX;                     // +0x04
    long                        PatchWorldY;                     // +0x08
    long                        Width;                           // +0x0C
    long                        Height;                          // +0x10
    CEngineMap*                 EngineMap;                       // +0x14
    CIndexBuffer*               IndexBuffer;                     // +0x18
    CPatchTesselationEdgeStrip* EdgeStrips[4];                   // +0x1C
    CVertexBufferWin32*         BridgeVertexBuffers[4];          // +0x2C
    CIndexBuffer*               BridgeIndexBuffers[4];           // +0x3C
    long                        BridgePolyCount[4];              // +0x4C
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CTesselationData) == 0x5C);

#endif // FABLE_ENGINE_CTESSELATIONDATA_H
