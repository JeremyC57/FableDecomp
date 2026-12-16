// CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* type) -- the CChunkedFileChunk base inlined (CBaseClassNonCopyable base called, its vtable, Parent cleared, ChunkType zero-filled then the four type characters copied), this class's vtable, both sub-chunk arrays and CurrentChunkIndex cleared
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??0CChunkedFileSuperChunk@@QAE@PBD@Z -> ??0CChunkedFileSuperChunk@@IAE@PBD@Z (Ego_r + FableWin)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA8360, length 74 bytes.
// Leaf: ??0CChunkedFileSuperChunk@@IAE@PBD@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0.
// The manifest label "CShopItemDef::CShopItemDef" is propagated: vtables 0x0129E474 (CChunkedFileChunk) and 0x0129E4F0
// (CChunkedFileSuperChunk) in rtti-vtables.tsv; the landed C3DAnimFileObjectChunk constructor 0x00AB0020 calls this body
// as CChunkedFileSuperChunk(const char*). The out-of-line CChunkedFileChunk(const char*) is 0x00AA7590 (same base body).
// Layout: retail CArray is 12 bytes, so the super chunk is 0x2c (PDB 0x34) -- local model as in 0x00AB0020; the generated
// engine/CChunkedFileChunk.h and CChunkedFileSuperChunk.h are flat records without virtual functions (a constructor that
// stores both vtables needs the polymorphic classes) and the latter carries the PDB's 16-byte CArrays.
// Shape: the 5-byte ChunkType cleared by an inline memset (`mov [edi],edx ; mov [edi+4],dl`, the intrinsic's own zero
// and destination copy), the type copied by a 4-byte memcpy whose store lands after the derived vtable store; the
// derived members all share the eax zero of the base's Parent store.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#include <string.h>

struct CBaseClassNonCopyable {                  // vtable 0x0129A7C4
    virtual ~CBaseClassNonCopyable();
    protected: CBaseClassNonCopyable(); public:                    // 0x0099A2F0
};

#include "engine/CArray.h"

struct SCountBlock;

#include "engine/CCountedPointer.h"

class CChunkedFileSuperChunk;

class CChunkedFileChunk : public CBaseClassNonCopyable { public:      // vtable 0x0129E474, PDB sizeof 0x10
    char                    ChunkType[5];               // +0x04
    CChunkedFileSuperChunk* Parent;                     // +0x0c
    CChunkedFileChunk(const char* type) : Parent(0)     // out of line at 0x00AA7590
    {
        memset(ChunkType, 0, sizeof(ChunkType));
        memcpy(ChunkType, type, 4);
    }
    virtual ~CChunkedFileChunk();
};

class CChunkedFileSuperChunk : public CChunkedFileChunk { public:     // vtable 0x0129E4F0, retail sizeof 0x2c
    CArray<CCountedPointer<CChunkedFileChunk> > SubChunks;                 // +0x10
    CArray<CCountedPointer<CChunkedFileChunk> > RegisteredSubChunkTypes;   // +0x1c
    unsigned long                               CurrentChunkIndex;         // +0x28
protected:
    CChunkedFileSuperChunk(const char* type);
public:
    virtual ~CChunkedFileSuperChunk();
};

CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* type)
    : CChunkedFileChunk(type), CurrentChunkIndex(0)
{
}