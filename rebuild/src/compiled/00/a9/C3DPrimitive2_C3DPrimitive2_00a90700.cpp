// C3DPrimitive2::C3DPrimitive2() -- vtable, then every pointer, count and status cleared, the recorded texture stages set to "none" (-1, -1, no blank textures), no recorded constants, recorded frame -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A90700, length 137 bytes.
// Leaf: ??0C3DPrimitive2@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Shape: a root polymorphic class: the vtable store comes first, then the member initialisers in address
// order from one zero register (ecx; `this` moves to eax) and `or edx,-1` for the -1 words; MaterialIndex,
// AverageTextureStretch, the vertex/triangle/index counts, VertexStreamFlags and InitFlags stay uninitialised.
// The member objects (sphere, CArrays, scoped_ptrs, counted pointer, texture stages) zero through their own
// inline constructors.
// Retail C3DPrimitive2 (0xa0 bytes): the PDB layout (Ego_r 0xac) with retail's 12-byte CArrays, which puts every
// member after ClothPrimitives 4 bytes lower and every member after PartitionedMeshSourceIndexBuffer 8 bytes lower
// (as the landed 0x00A93380 / 0x00A89380 models found). Vtable 0x0129DF94 (rtti-vtables.tsv).
class CVertexBufferWin32;
class CIndexBuffer;
struct CStaticBlock;
struct CAnimatedBlock;
class C3DClothPrimitive;
class C3DMeshPartitionElement;
namespace N3DPrimitive { class CDeviceIndependent; }

class C3DBoundingSphere { public:                           // centre + radius, zeroed as dwords (landed 0x00A98100 model)
    long m_x, m_y, m_z, m_radiusBits;
    C3DBoundingSphere() : m_x(0), m_y(0), m_z(0), m_radiusBits(0) { }
};
#include "engine/CArray.h"
template<class T> struct scoped_ptr {
    T* m_p;
    scoped_ptr() : m_p(0) { }
};
#include "engine/CCountedPointer.h"
class C3DTextureStages { public:                            // 12 bytes (PDB)
    long DiffuseTextureStage;                        // +0
    long BumpTextureStage;                           // +4
    bool UseBlankTextures;                           // +8
    C3DTextureStages() : DiffuseTextureStage(-1), BumpTextureStage(-1), UseBlankTextures(false) { }
};

#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"
class C3DPrimitive2 : public CMovableResource { public:
    virtual ~C3DPrimitive2();
    virtual void RelocateData(long, void*, void*, long);

    long                                     MaterialIndex;               // +0x04
    long                                     RepeatingMeshReps;           // +0x08
    C3DBoundingSphere                        BoundingSphere;              // +0x0c
    float                                    AverageTextureStretch;       // +0x1c
    CArray<CCountedPointer<C3DClothPrimitive> > ClothPrimitives;          // +0x20
    scoped_ptr<N3DPrimitive::CDeviceIndependent> Data;                    // +0x2c
    scoped_ptr<CVertexBufferWin32>           VertexBuffer;                // +0x30
    scoped_ptr<CIndexBuffer>                 IndexBuffer;                 // +0x34
    unsigned long                            VertexBufferStatus;          // +0x38
    unsigned long                            IndexBufferStatus;           // +0x3c
    unsigned long                            StaticBlockCount;            // +0x40
    CStaticBlock*                            StaticBlocks;                // +0x44
    unsigned long                            AnimatedBlockCount;          // +0x48
    CAnimatedBlock*                          AnimatedBlocks;              // +0x4c
    unsigned long                            AnimatedBlocksStatus;        // +0x50
    unsigned long                            RepeatedBlocksStatus;        // +0x54
    unsigned long                            VertexCount;                 // +0x58
    unsigned long                            TriangleCount;               // +0x5c
    unsigned long                            IndexCount;                  // +0x60
    bool                                     UploadedFlag;                // +0x64
    unsigned char                            VertexStreamFlags;           // +0x65
    unsigned long                            InitFlags;                   // +0x68
    C3DTextureStages                         RecordedTextureStages;       // +0x6c
    void*                                    RecordedConstantData;        // +0x78
    long                                     RecordedFrame;               // +0x7c
    CArray<unsigned short>                   PartitionedMeshSourceIndexBuffer;   // +0x80
    CCountedPointer<C3DMeshPartitionElement> PartitionTree;               // +0x8c
    CArray<unsigned long>                    MirroredTextureVertexIndexList;     // +0x94   sizeof == 0xa0
    C3DPrimitive2();
};

C3DPrimitive2::C3DPrimitive2()
    : RepeatingMeshReps(0),
      VertexBufferStatus(0), IndexBufferStatus(0),
      StaticBlockCount(0), StaticBlocks(0), AnimatedBlockCount(0), AnimatedBlocks(0),
      AnimatedBlocksStatus(0), RepeatedBlocksStatus(0),
      UploadedFlag(false),
      RecordedConstantData(0), RecordedFrame(-1)
{
}