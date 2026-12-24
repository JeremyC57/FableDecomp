// C3DAnimFileMovementVectorChunk::CreateNewInstance() const -- a new "MVEC" C3DAnimFileMovementVectorChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DAnimFileMovementVectorChunk@@UBEPAVCChunkedFileChunk@@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAE400, 62 bytes (+ int3 padding), thiscall.
// Identity: C3DAnimFileMovementVectorChunk::CreateNewInstance() const -- proven; evidence: it is slot 9 of vtable 0x0129E83C (RTTI .?AVC3DAnimFileMovementVectorChunk@@ :
//   CChunkedFileSuperChunk : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass) and builds an object with that same vtable; FableWin.pdb name set holds
//   ?CreateNewInstance@C3DAnimFileMovementVectorChunk@@UBEPAVCChunkedFileChunk@@XZ. Family G048 (8 chunk factories; each row's own catalog label agrees).
// Callees: operator new 0x00BFEA1A (0x38 bytes), CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char*) 0x00AA8360 (FableWin.pdb protected
//   ??0CChunkedFileSuperChunk@@IAE@PBD@Z; the catalog's "CShopItemDef::CShopItemDef" label is wrong), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10,
//   +0x28; FableWin.pdb ?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z).
// Shape: the derived constructor is inline (base call with the four-character type literal 0x0129E7A4, then the vtable store);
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
class CChunkedFileSuperChunk : public CChunkedFileChunk {
public:
    virtual ~CChunkedFileSuperChunk();                                                         // slot 0  0x00AA9600; the destructor 0x00AA8490 is defined in its own unit
    virtual int IsSuperChunk() const;                                                          // slot 3  0x00AA76A0
    virtual const CChunkedFileSuperChunk *GetAsSuperChunk() const;                             // slot 5  0x00AA76C0
    virtual CChunkedFileSuperChunk *GetAsSuperChunk();                                         // slot 6  0x00AA76B0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA8830
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA78C0
    virtual CChunkedFileChunk *CreateNewInstance() const = 0;                                  // slot 9
protected:
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk *) const;                     // slot 10  0x00AA8460
protected:
    CChunkedFileSuperChunk(const char* chunkType);           // 0x00AA8360
    struct SArray { void* start; void* finish; void* endOfStorage; };   // CArray<CCountedPointer<CChunkedFileChunk> >
    SArray SubChunks;                                        // +0x10
    SArray RegisteredSubChunkTypes;                          // +0x1c
    unsigned long CurrentChunkIndex;                         // +0x28
};
#include "engine/C3DVector.h"
class C3DAnimFileMovementVectorChunk : public CChunkedFileSuperChunk {
public:
    C3DAnimFileMovementVectorChunk() : CChunkedFileSuperChunk("MVEC") { }
public:
    // slot 0: the implicit destructor, 0x00AAEEB0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AAEE90
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AAE0F0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AAE2C0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AAE130
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AAE400
public:
    
    C3DVector Vector;                                        // +0x2c
};

CChunkedFileChunk* C3DAnimFileMovementVectorChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DAnimFileMovementVectorChunk);
}