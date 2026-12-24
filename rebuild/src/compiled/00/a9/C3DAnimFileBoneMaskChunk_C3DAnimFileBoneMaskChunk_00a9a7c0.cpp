// C3DAnimFileBoneMaskChunk::~C3DAnimFileBoneMaskChunk() -- compiler-generated destructor: free the EnableMask array block, then ~CChunkedFileChunk
// Leaf: ??1C3DAnimFileBoneMaskChunk@@UAE@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9A7C0, 27 bytes, thiscall, tail jump to CChunkedFileChunk::~CChunkedFileChunk 0x00AA75C0.
// Identity (proven): the sole caller 0x00AB0B53 is the scalar deleting destructor 0x00AB0B50, slot 0 of vtable 0x0129E980
//   (rtti-vtables.tsv, RTTI .?AVC3DAnimFileBoneMaskChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass). No vtable
//   store inside: the destructor is compiler-generated (Ego_r.pdb ??1C3DAnimFileBoneMaskChunk@@UAE@XZ). The member freed
//   (+0x10) is Ego_r C3DAnimFileBoneMaskChunk::EnableMask (CArray<bool>). The catalog label "CTCInventoryItem::OnDie" is
//   propagated. The tail target 0x00AA75C0 stores the CChunkedFileChunk vtable 0x0129E474 (its own user dtor,
//   ??1CChunkedFileChunk@@UAE@XZ).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate), ??1CChunkedFileChunk@@UAE@XZ 0x00AA75C0 (tail jump).
// Layout: Ego_r.pdb C3DAnimFileBoneMaskChunk: CChunkedFileChunk (ChunkType char[5] +0x04, Parent +0x0C), EnableMask +0x10
//   (retail CArray<bool> = 12-byte STLport vector, one byte per element: the ctor 0x00AB0700 zeroes +0x10/+0x14/+0x18 and
//   WriteToFile 0x00AB06B0 reads `byte [start+i]` up to finish-start). engine/C3DAnimFileBoneMaskChunk.h and
//   engine/CChunkedFileChunk.h are flattened records (vptr as data), so the polymorphic chain is a local model.
// TU: both PDBs flag the destructor compgen=1, so the class declares none; a file-local helper that nothing calls makes the compiler write it out.
#include "engine/CArray.h"

#include "engine/CBaseClassNonCopyable.h"

class CChunkedFileSuperChunk;
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk : public CBaseClassNonCopyable {    // vtable 0x0129E474
protected:
    CChunkedFileChunk(const char* chunkType);               // 0x00AA7590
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
public:
    
    char                    ChunkType[5];                   // +0x04
    CChunkedFileSuperChunk* Parent;                         // +0x0C
};

class C3DAnimFileBoneMaskChunk : public CChunkedFileChunk { // vtable 0x0129E980
public:
    // slot 0: the implicit destructor, 0x00AB0B50
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AB0B30
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AB0110
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AB0790
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AB06B0
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AB0730
public:
    C3DAnimFileBoneMaskChunk();                             // 0x00AB0700
    static const char* GetStaticChunkType();
    CArray<bool> EnableMask;                                // +0x10
};

namespace {
// Fidelity: scaffolding, not retail: makes this object hold the implicit destructor. File-local, never called.
void DestroyOne(C3DAnimFileBoneMaskChunk* p) { p->C3DAnimFileBoneMaskChunk::~C3DAnimFileBoneMaskChunk(); }
}
