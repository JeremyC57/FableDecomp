// C3DMeshFileBoneChunk::CreateNewInstance() const -- registers `new C3DMeshFileBoneChunk` (inline ctor, 0x70 bytes) through factory slot 10
// Leaf: ?CreateNewInstance@C3DMeshFileBoneChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3D): slot 9 of C3DMeshFileBoneChunk's vftable 0x0129EB9C; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@C3DMeshFileBoneChunkFactory@@... on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class keeps its row-local retail-layout model, now with the PDB
//   virtuals of its vftable (the shared class header does not expand the constructor here as retail does).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9F00, length 96 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA8360 CChunkedFileSuperChunk ctor, 0x0099E4B0 CCharString ctor, vslot +0x28
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
CCharString __fastcall operator+(const char* left, const CCharString& right);          // 0x0099F690
CCharString __fastcall GFIntToCharString(long value);                                  // 0x0099F830

class CMatrix3x4 { public: float m_row[3][4]; };               // 48 bytes, copied with rep movsd
#include "engine/C3DVector.h"

class CChunkedFileSaver;
class CDataOutputStream { public:
    void WriteULong(unsigned long value);               // 0x00993EA0
    void WriteLong(long value);                         // 0x00993EB0
    void WriteFloat(float value);                       // 0x00993EE0
    void WriteBool(bool value);                         // 0x00993E30
    void WriteMatrix3x4(const CMatrix3x4& m);           // 0x00994070
    void WriteNullTerminatedString(const CCharString& s); // 0x00995AE0
};

// CChunkedFileChunk (0x10) -> CChunkedFileSuperChunk -> CChunkedFileSuperChunk (0x2c in retail).

// The chunk factory that owns CreateNewInstance(): a `new T` registered through virtual slot 10.
// ------------------------------------------------------------------------------------------------

class C3DMeshFileBoneChunk : public CChunkedFileSuperChunk { public:
    long        BoneIndex;        // +0x2c
    long        ParentIndex;      // +0x30
    long        FirstChildIndex;  // +0x34
    long        SiblingIndex;     // +0x38
    CMatrix3x4  Transform;        // +0x3c
    CCharString Name;             // +0x6c   (sizeof == 0x70, the factory's operator new size)
    C3DMeshFileBoneChunk() : CChunkedFileSuperChunk("BONE"), BoneIndex(-1) { ParentIndex = -1; FirstChildIndex = -1; SiblingIndex = -1; }
    C3DMeshFileBoneChunk(long boneIndex, const CMatrix3x4& transform);
    virtual const CCharString GetChunkDescription() const;                                  // slot 1 0x00ABD400
    virtual const CCharString GetChunkInfo() const;                                         // slot 2 0x00ABADD0
    virtual void ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&);       // slot 7 0x00ABA170
    virtual void WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const;                 // slot 8 0x00AB9EA0
    virtual CChunkedFileChunk* CreateNewInstance() const;                                          // slot 9 0x00AB9F00
};

CChunkedFileChunk* C3DMeshFileBoneChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileBoneChunk);
}
