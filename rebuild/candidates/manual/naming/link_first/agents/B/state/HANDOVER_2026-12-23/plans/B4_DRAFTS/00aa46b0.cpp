// C3DAnimFileXSequenceChunk::CreateNewInstance() const -- a new "XSEQ" C3DAnimFileXSequenceChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DAnimFileXSequenceChunk@@UBEPAVCChunkedFileChunk@@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA46B0, 83 bytes, thiscall, plain `ret`.
// Identity (proven): slot 9 of vtable 0x0129E194 (RTTI .?AVC3DAnimFileXSequenceChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass), and the
//   object it builds stores that same vtable; FableWin.pdb ?CreateNewInstance@C3DAnimFileXSequenceChunk@@UBEPAVCChunkedFileChunk@@XZ; Ego_r.pdb member
//   CompressedData (CArray<unsigned char>) at +0x10.
// Callees: operator new 0x00BFEA1A (0x1C bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129D4F8
//   "XSEQ"), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10, +0x28).
// Shape (family K052, representative 0x00AA46B0): the landed G048 factory 0x00A98AB0 with a CChunkedFileChunk base and the
//   member CArray's inline default constructor (three zero stores after the vtable store).
class CChunkedFileSuperChunk;
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk {
public:
    virtual ~CChunkedFileChunk();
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
protected:
    CChunkedFileChunk(const char* chunkType);                // 0x00AA7590
    
    char ChunkType[5];                                       // +0x04
    CChunkedFileSuperChunk* Parent;                          // +0x0C
};
#include "engine/CArray.h"
class C3DVertex2;
class C3DAnimFileXSequenceChunk : public CChunkedFileChunk {
public:
    C3DAnimFileXSequenceChunk() : CChunkedFileChunk("XSEQ") { }
public:
    virtual ~C3DAnimFileXSequenceChunk() { }                                                   // slot 0  0x00AA49F0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA49D0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA48D0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA4650
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AA46B0
public:
    
    CArray<unsigned char> CompressedData;                                     // +0x10
};
CChunkedFileChunk* C3DAnimFileXSequenceChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DAnimFileXSequenceChunk);
}