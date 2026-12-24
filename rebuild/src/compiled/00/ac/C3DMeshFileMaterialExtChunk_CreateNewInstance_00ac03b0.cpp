// C3DMeshFileMaterialExtChunk::CreateNewInstance() const -- a new "MTLE" C3DMeshFileMaterialExtChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DMeshFileMaterialExtChunk@@UBEPAVCChunkedFileChunk@@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC03B0, 62 bytes (+ int3 padding), thiscall.
// Identity: C3DMeshFileMaterialExtChunk::CreateNewInstance() const -- proven; evidence: it is slot 9 of vtable 0x0129EE90 (RTTI .?AVC3DMeshFileMaterialExtChunk@@ :
//   CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass) and builds an object with that same vtable; FableWin.pdb name set holds
//   ?CreateNewInstance@C3DMeshFileMaterialExtChunk@@UBEPAVCChunkedFileChunk@@XZ. Family G048 (8 chunk factories; each row's own catalog label agrees).
// Callees: operator new 0x00BFEA1A (0x14 bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (FableWin.pdb protected
//   ??0CChunkedFileChunk@@IAE@PBD@Z), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10,
//   +0x28; FableWin.pdb ?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z).
// Shape: the derived constructor is inline (base call with the four-character type literal 0x0129EDCC, then the vtable store);
//   the null result of new still goes through InitNewInstance; no EH frame (built without /GX).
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
    CChunkedFileSuperChunk* Parent;                          // +0x0c
};
#include "engine/C3DVector.h"
class C3DMeshFileMaterialExtChunk : public CChunkedFileChunk {
public:
    C3DMeshFileMaterialExtChunk() : CChunkedFileChunk("MTLE") { }
public:
    // slot 0: the implicit destructor, 0x00AC1940
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AC1920
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00ABFD70
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AC02D0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00ABFDE0
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AC03B0
public:
    
    unsigned long SelfIllumination;                          // +0x10
};

CChunkedFileChunk* C3DMeshFileMaterialExtChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileMaterialExtChunk);
}