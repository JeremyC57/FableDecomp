// C3DMeshFileTransformationChunk::C3DMeshFileTransformationChunk(const CMatrix3x4&) -- base chunk "TRFM", Transform copied (rep movsd 12 dwords)
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9BB0, length 48 bytes.
// Callees: 0x00AA8360 CChunkedFileSuperChunk ctor
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
// Leaf: ??0C3DMeshFileTransformationChunk@@QAE@ABVCMatrix3x4@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"
class C3DVector  { public: float X, Y, Z; };                   // trivial default constructor (retail leaves it uninitialised)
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
    C3DMeshFileTransformationChunk();
    C3DMeshFileTransformationChunk(const CMatrix3x4& transform);
    virtual const CCharString GetChunkDescription() const;                                  // slot 1
    virtual const CCharString GetChunkInfo() const;                                         // slot 2 0x00AB9C30
    virtual void ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&);       // slot 7
    virtual void WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const;                 // slot 8
    virtual CChunkedFileChunk* CreateNewInstance() const;                                   // slot 9
    CMatrix3x4 Transform;          // +0x2c (PDB +0x34)   sizeof == 0x5c
};

C3DMeshFileTransformationChunk::C3DMeshFileTransformationChunk(const CMatrix3x4& transform)
    : CChunkedFileSuperChunk("TRFM"), Transform(transform)
{
}
