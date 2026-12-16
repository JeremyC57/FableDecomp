// C3DMeshFileXAnimatedPrimitiveBlockChunk::CreateNewInstance() const -- registers `new C3DMeshFileXAnimatedPrimitiveBlockChunk` (inline ctor, 0x60 bytes) through factory slot 10
// Leaf: ?CreateNewInstance@C3DMeshFileXAnimatedPrimitiveBlockChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3D): slot 9 of C3DMeshFileXAnimatedPrimitiveBlockChunk's vftable 0x0129E404; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@C3DMeshFileXAnimatedPrimitiveBlockChunkFactory@@... on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class keeps its row-local retail-layout model, now with the PDB
//   virtuals of its vftable (the shared class header does not expand the constructor here as retail does).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA5C20, length 96 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA8360 CChunkedFileSuperChunk ctor, 0x00AD9030 CVertexGroupBlock ctor, vslot +0x28 RegisterNewChunk
// Retail TLC has no BonesPerVertex member (PDB +0x54): GroupBlock (0x1c, out-of-line ctor) is followed directly by
// the two CArrays, whose six null pointers are stored from one register hoisted above the operator-new null test.
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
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
};

#include "engine/CArray.h"

class CChunkedFileSaver;
class CChunkedFileLoader;
class CDataOutputStream { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void WriteData(const void* data, unsigned long size);   // slot 4 (+0x10)
    void WriteULong(unsigned long value);               // 0x00993EA0
    void WriteLong(long value);                         // 0x00993EB0
    void WriteFloat(float value);                       // 0x00993EE0
    void WriteBool(bool value);                         // 0x00993E30
    void WriteMatrix3x4(const CMatrix3x4& m);           // 0x00994070
    void WriteNullTerminatedString(const CCharString& s); // 0x00995AE0
};
class CDataInputStream { public:
    virtual void v0(); virtual void v1();
    virtual unsigned long GetPosition();                // slot 2 (+0x08)
    CMatrix3x4 ReadMatrix3x4();                         // 0x00995340 (by value through the hidden pointer)
};

// CChunkedFileChunk (0x10: vptr, ChunkType[5], Parent) is the base of the X* chunks.

// CChunkedFileChunk (0x10) -> CChunkedFileSuperChunk -> CChunkedFileSuperChunk (0x2c in retail).

// The chunk factory that owns CreateNewInstance(): a `new T` registered through virtual slot 10.
// (rtti-vtables.tsv lists CreateNewInstance at slot 9 of the chunk's own vtable: the prototype chunk
// creates its sibling and registers it through slot 10; both models give the same bytes.)
// ------------------------------------------------------------------------------------------------

class CVertexGroupBlock { public:               // 0x1c bytes: a CArray and an STL map, built out of line
    unsigned char _body[0x1c];
    CVertexGroupBlock();                 // 0x00AD9030
};
class C3DIndexedBoneWeight { public: long BoneIndex; float Weight; };
class C3DMeshFileXAnimatedPrimitiveBlockChunk : public CChunkedFileSuperChunk { public:
    CVertexGroupBlock             GroupBlock;    // +0x2c (PDB +0x34)
    CArray<unsigned long>         VertexList;    // +0x48 (PDB +0x58)
    CArray<C3DIndexedBoneWeight>  BoneWeights;   // +0x54 (PDB +0x68)   sizeof == 0x60
    C3DMeshFileXAnimatedPrimitiveBlockChunk() : CChunkedFileSuperChunk("XAPB") {}
    virtual const CCharString GetChunkDescription() const;                                  // slot 1 0x00AA73B0
    virtual void ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&);       // slot 7 0x00AA6C70
    virtual void WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const;                 // slot 8 0x00AA5720
    virtual CChunkedFileChunk* CreateNewInstance() const;                                          // slot 9 0x00AA5C20
};

CChunkedFileChunk* C3DMeshFileXAnimatedPrimitiveBlockChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileXAnimatedPrimitiveBlockChunk);
}
