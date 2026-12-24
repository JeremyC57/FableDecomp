// C3DMeshFilePrimitiveChunk::C3DMeshFilePrimitiveChunk() -- "PRIM" super chunk with one material index of -1
// Leaf: ??0C3DMeshFilePrimitiveChunk@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABD080, length 80 bytes.
// Callees: CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char*) @ 0x00AA8360, CArray<long>::Resize(unsigned long, const long&) @ 0x004428F0.
// The manifest label (C3DAnimFileBoneMaskChunk) is propagated noise: the vtable stored is 0x0129ED74 =
// C3DMeshFilePrimitiveChunk and the literal @ 0x0129DEE4 is "PRIM". Base constructor, vtable, the inline CArray
// constructor zeroes the three pointers of MaterialIndices (+0x2c) after the vtable store, then the body resizes the
// array to one element (the fill value 0 is a literal bound to a const reference, homed in the one frame slot) and
// overwrites element 0 with -1. The Resize callee carries the manifest's `vector<unsigned int>::resize` label.
// Layout: the PDB (Ego_r) CChunkedFileSuperChunk is 0x34 bytes with 16-byte CArrays; retail's is 0x2c with 12-byte
// CArrays (begin/end/end-of-storage), which is why every derived member sits 8 bytes below the PDB offset and why
// the generated engine headers for these chunk classes cannot model the bodies -- a local model is used instead.
// NF64 (round 7, q10639): the local CArray<T> / CArrayLong stand-ins replaced by the shared engine/CArray.h (CArray<T> : std::vector<T>;
//   Ego_r.pdb MaterialIndices is CArray<long>); the inherited resize is kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE) and binds
//   ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z at 0x004428F0 (was CArrayLong::Resize).
class CChunkedFileSaver;

class CCharString { public:
    void* m_pData;                          // CBasicString<char> data block
    CCharString();                          // 0x0099E4B0
};

class CDataOutputStream { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void WriteBytes(const void* data, unsigned long size);   // slot 4 (+0x10)
    void WriteLONG(long value);                                    // 0x00993EB0
    void WriteULONG(unsigned long value);                          // 0x00993EA0
    void WriteFLOAT(float value);                                  // 0x00993EE0
    void WriteBOOL(bool value);                                    // 0x00993E30
    void WriteNullTerminatedString(const CCharString& text);       // 0x00995AE0
};

#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CArray.h"

#include "engine/CCountedPointer.h"

class CChunkedFileSuperChunk;

class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk { public:                  // PDB sizeof 0x10
public:
    virtual ~CChunkedFileChunk();                                                                 // slot 0  0x00AA8D50
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA75D0
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AA75F0
    virtual int IsSuperChunk() const;                                                          // slot 3  0x00AA7620
    virtual int IsUnknownType() const;                                                         // slot 4  0x00AA7610
    virtual CChunkedFileSuperChunk *GetAsSuperChunk();                                         // slot 6  0x00AA7630
    virtual const CChunkedFileSuperChunk *GetAsSuperChunk() const;                             // slot 5  0x00AA7640
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) = 0;    // slot 7
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const = 0;              // slot 8
    virtual CChunkedFileChunk *CreateNewInstance() const = 0;                                  // slot 9
protected:
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk *) const;                     // slot 10  0x00AA7690
public:

char ChunkType[5];                      // +0x04
    unsigned char _pad_0x09[3];
    CChunkedFileSuperChunk* Parent;         // +0x0c
    protected:
    CChunkedFileChunk(const char* type);    // 0x00AA7590 (Ego_r / FableWin: protected ??0...@@IAE@PBD@Z)
    public:
};

class CChunkedFileSuperChunk : public CChunkedFileChunk { public:   // retail sizeof 0x2c
    CArray<CCountedPointer<CChunkedFileChunk> > SubChunks;                 // +0x10
    CArray<CCountedPointer<CChunkedFileChunk> > RegisteredSubChunkTypes;   // +0x1c
    unsigned long CurrentChunkIndex;                                       // +0x28
    protected:
    CChunkedFileSuperChunk(const char* type);                              // 0x00AA8360 (Ego_r / FableWin: protected ??0...@@IAE@PBD@Z)
public:
    virtual ~CChunkedFileSuperChunk();                                                         // slot 0  0x00AA9600
    virtual int IsSuperChunk() const;                                                          // slot 3  0x00AA76A0
    virtual const CChunkedFileSuperChunk *GetAsSuperChunk() const;                             // slot 5  0x00AA76C0
    virtual CChunkedFileSuperChunk *GetAsSuperChunk();                                         // slot 6  0x00AA76B0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA8830
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA78C0
    virtual CChunkedFileChunk *CreateNewInstance() const = 0;                                  // slot 9
protected:
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk *) const;                     // slot 10  0x00AA8460
public:
    
    CCountedPointer<CChunkedFileChunk> FindFirstSubChunkOfType(const char* type) const; // 0x00AA7F40
};

class C3DMeshFilePrimitiveChunk : public CChunkedFileSuperChunk {
public:
    virtual ~C3DMeshFilePrimitiveChunk();                                                      // slot 0  0x00ABEEB0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00ABEE90
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00ABCF40
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00ABC390
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00ABD0D0
private: public:   // retail sizeof 0x3c (PDB 0x44)
    CArray<long> MaterialIndices;           // +0x2c (Ego_r.pdb CArray<long>)
    C3DMeshFilePrimitiveChunk();
};

C3DMeshFilePrimitiveChunk::C3DMeshFilePrimitiveChunk()
    : CChunkedFileSuperChunk("PRIM")        // literal @ 0x0129DEE4
{
    MaterialIndices.resize(1, 0);
    MaterialIndices[0] = -1;
}