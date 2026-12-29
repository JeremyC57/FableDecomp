// C3DClothPrimitive::C3DClothPrimitive(const C3DMeshFileClothChunk& chunk) -- build the cloth's particle program from the chunk: read the program from the chunk's data, take the material index, then add one C3DGroup2 per VGRP sub-chunk
// Leaf: ??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC3E00, 441 bytes, `ret 4`; 8-byte aligned frame, no EH frame. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CBaseClassNonCopyable 0x0099A2F0, operator new 0x00BFEA1A, CParticleProgram 0x00AE3550 / ReadFromFile 0x00AE3C30 / ReserveGroups 0x00AE3330 /
//   AddGroup 0x00AE37D0, CCountedPointer<CParticleProgram>::Reset 0x00AC3FF0, CMemoryDataInputStream 0x00994930 / ~CDataStream 0x00993B10,
//   CChunkedFileSuperChunk::CountSubChunksOfType 0x00AA7EA0, C3DMeshFileClothChunk::FindFirstGroup 0x00AC6490 / FindNextGroup 0x00AC6520,
//   C3DGroup2(const C3DMeshFileGroupChunk&) 0x00AC4150, free 0x00BFEA14.
// Shape: the group count is a named local (the program pointer is read after the count call), the code pointer too; the group local's vector frees its
//   buffer after each step.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CParticleProgram 0x00AC3FD0): only declared here
#include "engine/CCountedPointer.h"

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"

class CMovableResourceMemoryPool;
namespace N3DMeshAllocators { extern CMovableResourceMemoryPool* ClothMemoryPool; }   // 0x013D2D70: Ego_d.pdb ?ClothMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A (NF94, q11257; was g_ParticleMemoryPool)

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER                    // declares CountSubChunksOfType 0x00AA7EA0 and C3DGroup2(const C3DMeshFileGroupChunk&) 0x00AC4150
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK_CONTENTS
#include "engine/C3DMeshFileClothChunk.h"
#include "engine/C3DGroup2.h"

class CParticleProgram { public:
    CParticleProgram();                                            // 0x00AE3550
    bool ReadFromFile(CDataInputStream& in, CMovableResourceMemoryPool& pool);   // 0x00AE3C30
    void ReserveGroups(unsigned long count);                       // 0x00AE3330
    void AddGroup(const C3DGroup2& group);                         // 0x00AE37D0
    unsigned char _body[0x140];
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
    const void* data = chunk.PeekCompiledCode();
    CMemoryDataInputStream stream(data, chunk.GetCompiledCodeSize());
    ParticleProgram->ReadFromFile(stream, *N3DMeshAllocators::ClothMemoryPool);
    MaterialIndex = chunk.GetMaterialIndex();
    unsigned long groupCount = chunk.CountSubChunksOfType("VGRP");
    ParticleProgram->ReserveGroups(groupCount);
    CCountedPointer<const C3DMeshFileGroupChunk> group = chunk.FindFirstGroup();
    while (group.Data) {
        C3DGroup2 vertexGroup(*group.Data);
        ParticleProgram->AddGroup(vertexGroup);
        group = chunk.FindNextGroup(group);
    }
}
