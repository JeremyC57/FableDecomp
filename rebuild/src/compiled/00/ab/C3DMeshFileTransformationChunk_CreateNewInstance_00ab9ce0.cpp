// C3DMeshFileTransformationChunk::CreateNewInstance() const -- registers `new C3DMeshFileTransformationChunk` (inline default ctor: base chunk "TRFM" + identity Transform, 0x5c bytes) through virtual slot 10
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9CE0, length 108 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA8360 CChunkedFileSuperChunk ctor, vslot +0x28 InitNewInstance (slot 10, CChunkedFileSuperChunk::InitNewInstance 0x00AA8460).
// Shape: the default constructor (landed 0x00AB9BE0) is inlined into the factory: the vtable store
// precedes the twelve identity stores of the embedded CMatrix3x4 (its own inline constructor), nine
// zeros from edi in descending order then the three 1.0f. The null arm of `new` passes 0 to the
// registrar (tail-duplicated call). Same factory shape as the landed 0x00AA4B00.
// Leaf: ?CreateNewInstance@C3DMeshFileTransformationChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3D): slot 9 of C3DMeshFileTransformationChunk's vftable 0x0129EB54 (RTTI : CChunkedFileSuperChunk); the Ego_r.pdb and
//   FableWin.pdb name sets (a public const virtual: the prototype chunk creates its sibling). Was the made-up
//   ?CreateNewInstance@C3DMeshFileTransformationChunkFactory@@QAEPAVCChunkedFileChunk@@XZ on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class keeps its row-local retail-layout model (below), now with
//   the PDB virtuals, because the shared header declares the default constructor out of line where retail expands it here.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
//
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"
#include "engine/C3DVector.h"
class CMatrix3x4 { public:                                     // 48 bytes: three axis vectors and the position, copied with rep movsd
    C3DVector XAxis, YAxis, ZAxis, Position;
    CMatrix3x4() { SetIdentity(); }
    void SetIdentity()                                  // chained assignments: the stores run right to left
    {
        XAxis.Y = XAxis.Z = YAxis.X = YAxis.Z = ZAxis.X = ZAxis.Y = Position.X = Position.Y = Position.Z = 0.0f;
        XAxis.X = YAxis.Y = ZAxis.Z = 1.0f;
    }
};

class C3DMeshFileTransformationChunk : public CChunkedFileSuperChunk { public:
    C3DMeshFileTransformationChunk() : CChunkedFileSuperChunk("TRFM") {}
    virtual const CCharString GetChunkDescription() const;                                  // slot 1
    virtual const CCharString GetChunkInfo() const;                                         // slot 2 0x00AB9C30
    virtual void ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&);       // slot 7
    virtual void WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const;                 // slot 8
    virtual CChunkedFileChunk* CreateNewInstance() const;                                   // slot 9
    CMatrix3x4 Transform;          // +0x2c (PDB +0x34)   sizeof == 0x5c
};

CChunkedFileChunk* C3DMeshFileTransformationChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileTransformationChunk);
}
