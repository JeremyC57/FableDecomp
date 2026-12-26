// CLandscapePatchTesselator::SetBridgeVertexBufferSize(long) -- resizes BridgeVertexBuffer (+0x14), new vertices are default ones
// private: virtual void __thiscall CLandscapePatchTesselator::SetBridgeVertexBufferSize(long)
// Leaf: ?SetBridgeVertexBufferSize@CLandscapePatchTesselator@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B6CCF0.
// Name: Ego_r.pdb and FableWin.pdb; slot 4 of the vftable 0x012A2B3C.
#define FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#include "engine/CLandscapePatchTesselator.h"
namespace std { template <> void vector<CTVertexLandscapeBackground>::resize(size_type, const CTVertexLandscapeBackground&); }   // out of line in retail

void CLandscapePatchTesselator::SetBridgeVertexBufferSize(long size)
{
    CTVertexLandscapeBackground vertex;   // retail does not clear it: its default constructor is empty
    BridgeVertexBuffer.resize(size, vertex);
}
