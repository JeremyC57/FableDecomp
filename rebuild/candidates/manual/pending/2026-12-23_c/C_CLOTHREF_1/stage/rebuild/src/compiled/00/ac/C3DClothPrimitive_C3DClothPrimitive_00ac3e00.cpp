// C3DClothPrimitive::C3DClothPrimitive(const C3DMeshFileClothChunk& chunk) -- build the cloth's particle program from the chunk: read the program from the chunk's data, take the material index, then add one C3DGroup2 per VGRP sub-chunk
// Leaf: ??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z
// NF131 (2026-11-20, q6182): the row-local CMemoryDataInputStream ctor declaration respelled in place to the PDB (const void*, unsigned long):
//   ??0CMemoryDataInputStream@@QAE@PBXK@Z (Ego_r.pdb 0x00AFCA20 + FableWin.pdb 0x030849C0), the spelling the other landed callers of 0x00994930 bind.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members references->RefCount, destroy->DeleteFunc, object->Data are the header CCPPointerInfo's (same offsets).
// Retail @ 0x00AC3E00, 441 bytes (`ret 4`; 8-byte aligned frame, no EH frame under the lane's /O2 flags). Callees: CBase
//   0x0099A2F0, operator new 0x00BFEA1A, CParticleProgram ctor 0x00AE3550 / ReadFromFile 0x00AE3C30 / AddGroup 0x00AE37D0,
//   the group reserve 0x00AE3330 (manifest "CSpellContainerList::AddChild" is propagated), CCountedPointer::Reset 0x00AC3FF0,
//   CountSubChunksOfType 0x00AA7EA0, the cloth chunk's FindFirst/FindNext group finders 0x00AC6490 / 0x00AC6520 (manifest
//   "C3DMeshFileSubMeshChunk::FindFirstBone/FindNextBone" is propagated), C3DGroup2 ctor 0x00AC4150, free 0x00BFEA14.
// Shape: the VGRP count is a named local (the program pointer is fetched after the count call); the data pointer is a
//   named local as in ReadCompressedFileData 0x00A4DF10; the group local's vector frees its buffer after the step.
// Layout: C3DClothPrimitive ParticleProgram CCountedPointer +4, MaterialIndex +0x10 (landed SaveBinary 0x00AC3B00);
//   C3DMeshFileClothChunk MaterialIndex +0x30, program data (STLport vector) +0x38; C3DGroup2 BoneIndex +0 / VertexBlends +4
//   (landed 0x00AC4150); retail CMemoryDataInputStream 0x1c.
// NF188 (2026-11-20, q4251): the row-local CDataInputStream / CMemoryDataInputStream models (a user-declared destructor that
//   bound a CMemoryDataInputStream dtor spelling at 0x00993B10) are replaced by the shared engine/CDataInputStream.h /
//   engine/CMemoryDataInputStream.h classes, whose compiler-generated destructor calls ~CDataStream 0x00993B10 directly
//   (??1CDataStream@@UAE@XZ, Ego_r.pdb 0x00AFBBB0 + FableWin.pdb 0x03080440; engine/CDataInputStream.h retry11a note).
extern "C" void __cdecl free(void* block);        // 0x00BFEA14

#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CParticleProgram 0x00AC3FD0): only declared here
#include "engine/CCountedPointer.h"

template <class T> class CArray { public:                 // retail STLport vector layout
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    ~CArray() { if (_M_start) free(_M_start); }
    unsigned long size() const { return _M_finish - _M_start; }
    const void* GetData() const { return size() ? (const void*)_M_start : (const void*)this; }
};

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"

class CMovableResourceMemoryPool;
namespace N3DMeshAllocators { extern CMovableResourceMemoryPool* ClothMemoryPool; }   // 0x013D2D70: Ego_d.pdb ?ClothMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A (NF94, q11257; was g_ParticleMemoryPool)

class C3DVertexBlend2 { public: unsigned long VertexIndex; float BlendValue; };
class C3DMeshFileGroupChunk;
class C3DGroup2 { public:
    long BoneIndex;                                // +0x00
    CArray<C3DVertexBlend2> VertexBlends;          // +0x04
    C3DGroup2(const C3DMeshFileGroupChunk& chunk); // 0x00AC4150
};

class CParticleProgram { public:
    CParticleProgram();                                            // 0x00AE3550
    bool ReadFromFile(CDataInputStream& in, CMovableResourceMemoryPool& pool);   // 0x00AE3C30
    void ReserveGroups(unsigned long count);                       // 0x00AE3330
    void AddGroup(const C3DGroup2& group);                         // 0x00AE37D0
    unsigned char _body[0x140];
};

class C3DMeshFileClothChunk { public:
    unsigned char _00[0x30];
    unsigned long MaterialIndex;                   // +0x30
    unsigned long _34;
    CArray<unsigned char> ProgramData;             // +0x38
    unsigned long CountSubChunksOfType(const char* type) const;    // 0x00AA7EA0
    CCountedPointer<const C3DMeshFileGroupChunk> FindFirstGroup() const;   // 0x00AC6490
    CCountedPointer<const C3DMeshFileGroupChunk> FindNextGroup(const CCountedPointer<const C3DMeshFileGroupChunk>& current) const;   // 0x00AC6520
};


class C3DClothPrimitive : public CBaseClassNonCopyable {
public:
    CCountedPointer<CParticleProgram> ParticleProgram;   // +0x04
    unsigned long PrimitiveIndex;                        // +0x0c
    unsigned long MaterialIndex;                         // +0x10
    C3DClothPrimitive(const C3DMeshFileClothChunk& chunk);
    virtual ~C3DClothPrimitive();                        // 0x00AC3B80; written in both PDBs (compgen=0)
};

C3DClothPrimitive::C3DClothPrimitive(const C3DMeshFileClothChunk& chunk)
{
    ParticleProgram.Reset(new CParticleProgram);
    const void* data = chunk.ProgramData.GetData();
    CMemoryDataInputStream stream(data, chunk.ProgramData.size());
    ParticleProgram->ReadFromFile(stream, *N3DMeshAllocators::ClothMemoryPool);
    MaterialIndex = chunk.MaterialIndex;
    unsigned long groupCount = chunk.CountSubChunksOfType("VGRP");
    ParticleProgram->ReserveGroups(groupCount);
    CCountedPointer<const C3DMeshFileGroupChunk> group = chunk.FindFirstGroup();
    while (group.Data) {
        C3DGroup2 vertexGroup(*group.Data);
        ParticleProgram->AddGroup(vertexGroup);
        group = chunk.FindNextGroup(group);
    }
}