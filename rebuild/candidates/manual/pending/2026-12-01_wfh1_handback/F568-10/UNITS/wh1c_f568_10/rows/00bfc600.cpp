// CPatchTesselationEdgeStrip::Load(CDataInputStream& stream, CMovableResource* resource) -- read StartPos and Size (words) and the Vertical flag from the stream, then load the four vertex arrays through the LoadVerts<T> member template; false as soon as one fails
// Leaf: ?Load@CPatchTesselationEdgeStrip@@QAE_NAAVCDataInputStream@@PAVCMovableResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFC600, length 360 bytes (+ int3 padding), `ret 8`.
// Identity: Ego_r.pdb 0x00A4AEB0 / FableWin.pdb 0x02E03980 ?Load@CPatchTesselationEdgeStrip@@QAE_NAAVCDataInputStream@@PAVCMovableResource@@@Z
//   (Engine_Landscape_Tesselation_Edge_Strip.obj in both); declared by engine/CPatchTesselationEdgeStrip.h FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD (F568-10).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the slow path of the inline reads);
// LoadVerts<CVertex> 0x00BFC880, LoadVerts<CFanBaseVertex> 0x00BFCA20, LoadVerts<CWaterVertex> 0x00BFCBC0,
// LoadVerts<CWaterFanBaseVertex> 0x00BFCD60 (the four instantiations in member order, as the landed Save 0x00BFC770; the PDB
// private AAE spellings by reference, each target's landed self).
// Layout: engine/CPatchTesselationEdgeStrip.h (Ego_r.pdb, 0x2c bytes); the stream reader is the inline CDataInputStream::Read of
// engine/CDataInputStream.h FABLE_RETAIL_CDATAINPUTSTREAM (StreamPos +4, CurrentSourcePtr +0xC, SourceChunkBytesRemaining +0x14).
// Shape: each value is an inline ReadUWORD / ReadEBOOL whose local shares one frame slot; the flag is `value != 0` (setne); the
// four loads are early-returning tests with the last one's bool as the result.
#include "fable_compiler.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD
#include "engine/CDataInputStream.h"
#include "engine/CPatchTesselationEdgeStrip.h"

bool CPatchTesselationEdgeStrip::Load(CDataInputStream& stream, CMovableResource* resource)
{
    StartPos = stream.ReadUWORD();
    Size = stream.ReadUWORD();
    Vertical = stream.ReadEBOOL();
    if (!LoadVerts(Verts, stream, resource))
        return false;
    if (!LoadVerts(FanBaseVerts, stream, resource))
        return false;
    if (!LoadVerts(WaterVerts, stream, resource))
        return false;
    if (!LoadVerts(WaterFanBaseVerts, stream, resource))
        return false;
    return true;
}
