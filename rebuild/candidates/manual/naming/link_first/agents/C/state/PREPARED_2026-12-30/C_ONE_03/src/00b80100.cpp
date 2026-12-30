// CWaterPatchTesselatorBase::SetBridgeVertexBufferSize(long size) -- resize the bridge vertex buffer to `size` vertices (CTVertexSeaBackground instantiation)
// Leaf: ?SetBridgeVertexBufferSize@?$CWaterPatchTesselatorBase@VCTVertexSeaBackground@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B80100, 26 bytes (+6 int3 padding), thiscall; vtable 0x012A334C slot 4 (rtti-vtables.tsv).
//   PDB name ?SetBridgeVertexBufferSize@?$CWaterPatchTesselatorBase@VCTVertexSeaBackground@@@@EAEXJ@Z (private virtual). The catalog's
//   "vfunc_N" label is the slot number.
// Callees: the CArray (STLport vector<CTVertexSeaBackground>) resize(size_type, const CTVertexSeaBackground&) 0x00B80120 (out of line).
// Layout: Ego_r.pdb CWaterPatchTesselatorBase<T> (BridgeVertexBuffer at PDB +0x18) re-based on the retail bytes: the
//   12-byte retail CArray sits at +0x14. No generated engine header for the template.
// Shape: STLport's one-argument `resize(n)` = `resize(n, _Tp())` inlined: the element's empty user constructor leaves the
//   frame temporary unwritten, the two-argument resize runs out of line on the member (`add ecx,14h`).
#include "stlport/fable_containers.h"
class CTVertexSeaBackground {                      // 12 bytes (Ego_r.pdb CGenericVertex<CTVertexSeaBackgroundBase>)
public:
    CTVertexSeaBackground() {}                     // no initialisation (retail's resize temporary is left unwritten)
    float X;                                       // +0x00
    float Y;                                       // +0x04
    float Z;                                       // +0x08
};
template <> void std::vector<CTVertexSeaBackground, std::allocator<CTVertexSeaBackground> >::resize(unsigned int, CTVertexSeaBackground const &);  // 0x00B80120



class CPatchTesselationEdgeStrip;
enum LANDSCAPE_EDGE_STRIP_SIDE { LANDSCAPE_EDGE_STRIP_SIDE_NONE };

template <class T> class CWaterPatchTesselatorBase {
private:
    virtual void TesselateEdge(CPatchTesselationEdgeStrip* strip, long a, long b, bool c, bool d,
                               LANDSCAPE_EDGE_STRIP_SIDE side, unsigned short* indices);   // slot 0
    virtual long GetBridgeVertexBufferSize();                  // slot 1
    virtual unsigned char* GetBridgeVertexBufferAsCArray();    // slot 2
    virtual long GetSizeOfVertex();                            // slot 3 (0x00B7ECE0, landed)
    virtual void SetBridgeVertexBufferSize(long size);         // slot 4
    unsigned char _base[0x10];                                 // +0x04 tesselator state
    std::vector<T> BridgeVertexBuffer;                              // +0x14
};

template <class T> void CWaterPatchTesselatorBase<T>::SetBridgeVertexBufferSize(long size)
{
    BridgeVertexBuffer.resize(size);
}

template void CWaterPatchTesselatorBase<CTVertexSeaBackground>::SetBridgeVertexBufferSize(long);
