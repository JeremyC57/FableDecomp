// CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk*) const -- copy this super chunk's registered sub-chunk types into the new instance (reached through its GetAsSuperChunk) and hand the instance back
// Leaf: ?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA8460, length 34 bytes.
// Identity (P4A_E3D; T3 nf320 / nf321 / nf422): slot 10 of the CChunkedFileSuperChunk vftables; the Ego_r.pdb (0x00C1D310) and FableWin.pdb
//   name sets; declared by engine/CChunkedFileSuperChunk.h (FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK, its untyped-array branch). Was the row-local
//   ?InitNewInstance@CChunkedFileSuperChunk_Retail@@QBEPAUCChunkedFileChunk_Retail@@PAU2@@Z on CChunkedFileChunk_Retail /
//   CChunkedFileSuperChunk_Retail models. The registered-types arrays are read through the row's CRetailChunkArray view (12 bytes, as
//   retail), so the callee keeps its spelling: the vector operator= 0x00AA9330 (an STLport instance, agent B's lane; for_B.tsv).
// Callees: CChunkedFileChunk vtable slot 6 GetAsSuperChunk() (+0x18, the non-const overload @
// 0x00AA76B0 / 0x00AA7630), CArray<CCountedPointer<CChunkedFileChunk>>::operator= @ 0x00AA9330
// (auto-named "Vector_Assign_CountedPointerEntity_v2"; `ret 4`, the source by reference).
// Mangled name from the manifest: ?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z
// (protected virtual, const). Retail layout = engine/CChunkedFileSuperChunk.h minus 4 per CArray
// (12-byte arrays): SubChunks +0x10, RegisteredSubChunkTypes +0x1c -- hence the `_Retail` model.
// The destination array address is formed from the virtual call's result (`add eax,1Ch`), the
// source from `this` (`add edi,1Ch`) only after the call, so the super-chunk pointer is a named
// local (VC evaluates the assignment's right operand first otherwise), and the destination array
// is addressed into its own named pointer (`add eax,1Ch ; mov ecx,eax` rather than a `lea` into
// ecx); the argument is returned unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"

struct CCountedChunk { void* m_pObject; void* m_pCount; };

struct CRetailChunkArray {                                  // retail CArray<CCountedPointer<CChunkedFileChunk>>: {first, last, end}
    CCountedChunk* first; CCountedChunk* last; CCountedChunk* end_of_storage;
    CRetailChunkArray& operator=(const CRetailChunkArray& other);   // 0x00AA9330
};

CChunkedFileChunk* CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk* instance) const
{
    CChunkedFileSuperChunk* super = instance->GetAsSuperChunk();
    CRetailChunkArray* types = (CRetailChunkArray*)super->RegisteredSubChunkTypes;
    *types = *(const CRetailChunkArray*)RegisteredSubChunkTypes;
    return instance;
}
