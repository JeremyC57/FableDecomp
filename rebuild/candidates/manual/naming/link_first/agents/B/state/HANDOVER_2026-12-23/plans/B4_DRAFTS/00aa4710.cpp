// C3DAnimFileXLoader::C3DAnimFileXLoader() -- build the anim-file loader and register the XSEQ / XALO extension chunk types
// Leaf: ??0C3DAnimFileXLoader
// Name fix (NF202, 2026-11-20, q12220..q12223): the four C3DAnimFileLoader sub-chunk registrars are Register<X>SubChunkType in both PDBs (Ego_r.pdb 0x00B97E00 / 0x00B97E70 / 0x00B97EE0 / 0x00B97F50, FableWin.pdb 0x032045A0 / 0x03204670 / 0x03204740 / 0x03204810; no Add<X>SubChunkType in either), respelled in place in the local model (was Add<X>SubChunkType).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA4710, length 365 bytes.
// Identity: stores vtable 0x0129E1E4 after the C3DAnimFileLoader base ctor; the prototype chunks store the
//          C3DAnimFileXSequenceChunk (0x0129E194, "XSEQ" @ 0x0129D4F8) and C3DAnimFileXAllocationSizeChunk
//          (0x0129E144, "XALO" @ 0x0129D500) vtables (rtti-vtables.tsv).
// Callees: C3DAnimFileLoader::C3DAnimFileLoader @ 0x00A999B0, CChunkedFileChunk::CChunkedFileChunk(const char*) @ 0x00AA7590,
//          ~CChunkedFileChunk @ 0x00AA75C0, the three sub-chunk-type registrars @ 0x00A98C80 (into ObjectChunkType +0x18),
//          0x00A98DC0 (MovementVectorChunkType +0x38), 0x00A98D20 (HelpersChunkType +0x30) -- each clones the prototype
//          (slot 9 CreateNewInstance), adds it to the parent chunk type and returns the CCountedPointer by value
//          (manifest "CGuiVarTransferStruct::Add" is propagated); operator delete @ 0x00BFE9BC, free @ 0x00BFEA14.
// Shape: each prototype lives in its own block (one shared frame slot); the returned CCountedPointer is a named
//          block local declared after it, so it is released first (count block: references, __fastcall deleter,
//          object) and its dtor's two clearing stores survive (an unnamed temporary loses them as dead stores);
//          then the prototype's implicit dtor frees the XSEQ byte array and calls the base dtor.
// Layout: PDB C3DAnimFileLoader (struct_layouts_egor.tsv): CChunkedFileLoader base 0x10, RootChunkType +0x10,
//          ObjectChunkType +0x18 .. TimingEventChunkType +0x48, ChunkTypes +0x50. No engine header exists for the loaders.
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14

#include "engine/CCountedPointer.h"

#include "engine/CArray.h"

class CChunkedFileSuperChunk;
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk { public:                  // PDB sizeof 0x10
    char ChunkType[5];                      // +0x04
    unsigned char _pad_0x09[3];
    CChunkedFileSuperChunk* Parent;         // +0x0c
    protected:
    CChunkedFileChunk(const char* type);    // 0x00AA7590 (Ego_r / FableWin: protected ??0...@@IAE@PBD@Z)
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
};
class C3DAnimFileXSequenceChunk : public CChunkedFileChunk {
public:
    // slot 0: the implicit destructor, 0x00AA49F0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA49D0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA48D0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA4650
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AA46B0
private: public:          // 0x1c
    CArray<unsigned char> CompressedData;   // +0x10
    C3DAnimFileXSequenceChunk() : CChunkedFileChunk("XSEQ") {}
};
class C3DAnimFileXAllocationSizeChunk : public CChunkedFileChunk {
public:
    // slot 0: the implicit destructor, 0x00AA4990
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA4970
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA4570
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA4500
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AA4530
private: public:    // 0x14
    unsigned long AllocSize;                // +0x10
    C3DAnimFileXAllocationSizeChunk() : CChunkedFileChunk("XALO") {}
};

struct C3DAnimFileLoader {                  // 0x60
    C3DAnimFileLoader();                    // 0x00A999B0
    virtual ~C3DAnimFileLoader();
    unsigned char _chunkedFileLoader[0x0c]; // +0x04 CChunkedFileLoader body
    CCountedPointer<CChunkedFileChunk> RootChunkType;            // +0x10
    CCountedPointer<CChunkedFileChunk> ObjectChunkType;          // +0x18
    CCountedPointer<CChunkedFileChunk> SequenceChunkType;        // +0x20
    CCountedPointer<CChunkedFileChunk> BoneMaskChunkType;        // +0x28
    CCountedPointer<CChunkedFileChunk> HelpersChunkType;         // +0x30
    CCountedPointer<CChunkedFileChunk> MovementVectorChunkType;  // +0x38
    CCountedPointer<CChunkedFileChunk> MovementTrackChunkType;   // +0x40
    CCountedPointer<CChunkedFileChunk> TimingEventChunkType;     // +0x48
    CArray<CChunkedFileChunk*>         ChunkTypes;               // +0x50
    CCountedPointer<CChunkedFileChunk> RegisterObjectSubChunkType(const CChunkedFileChunk& prototype);          // 0x00A98C80
    CCountedPointer<CChunkedFileChunk> RegisterMovementVectorSubChunkType(const CChunkedFileChunk& prototype);  // 0x00A98DC0
    CCountedPointer<CChunkedFileChunk> RegisterHelpersSubChunkType(const CChunkedFileChunk& prototype);         // 0x00A98D20
};

class C3DAnimFileXLoader : public C3DAnimFileLoader { public:
    C3DAnimFileXLoader();
    virtual ~C3DAnimFileXLoader();
};

C3DAnimFileXLoader::C3DAnimFileXLoader()
{
    {
        C3DAnimFileXSequenceChunk prototype;
        CCountedPointer<CChunkedFileChunk> registered = RegisterObjectSubChunkType(prototype);
    }
    {
        C3DAnimFileXSequenceChunk prototype;
        CCountedPointer<CChunkedFileChunk> registered = RegisterMovementVectorSubChunkType(prototype);
    }
    {
        C3DAnimFileXAllocationSizeChunk prototype;
        CCountedPointer<CChunkedFileChunk> registered = RegisterHelpersSubChunkType(prototype);
    }
}