// CLocalDetailPrimitiveMesh::Load(CDataInputStream& in) -- read the primitive's bounding box (+0x08), bounding sphere (+0x20), placement matrix (+0x38) and scale (+0x68) from the binary stream; always succeeds
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFA0F0, length 432 bytes (`ret 4`).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (the slow path of the inline read).
// Layout: Ego_r.pdb CLocalDetailPrimitiveMesh: Matrix (CMatrix3x4) +0x38, Scale +0x68; the 0x18/0x10-byte blocks at +0x08/+0x20 are the
//   C3DBoundingBox/C3DBoundingSphere of the CLocalDetailPrimitive base (no engine header). CDataInputStream as in the landed
//   CPSCOrbit::ReadBinary 0x00B16F60 (StreamPos +4, CurrentSourcePtr +0xc, SourceChunkBytesRemaining +0x14).
// Shape: the stream's inline template Read<T>(T&) (64-bit position check, in-chunk memcpy or the overflow call); the scale is read
//   into a local (homed in the dead `in` argument slot) and then stored.
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
class CDataInputStream { public:
    void* __vftable;
    unsigned long StreamPos;                            // +0x04
    long StreamSize;                                    // +0x08
    const unsigned char* CurrentSourcePtr;              // +0x0c
    unsigned long SourceChunkStreamPos;                 // +0x10
    long SourceChunkBytesRemaining;                     // +0x14
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 p) { return p >= 0 && p <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* dst, long size) {
        __int64 np = (__int64)(StreamPos + size);
        if (!IsValidPosition(np)) return;
        if (SourceChunkBytesRemaining >= size) {
            memcpy(dst, CurrentSourcePtr, size); CurrentSourcePtr += size; SourceChunkBytesRemaining -= size; StreamPos += size;
        } else ReadWithSrcChunkOverflow((unsigned char*)dst, size);
    }
    template <class T> FABLE_FORCEINLINE void Read(T& value) { Read(&value, sizeof(T)); }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};
// Leaf: ?Load@CLocalDetailPrimitiveMesh@@UAE_NAAVCDataInputStream@@@Z
// P4A_R11B5: the PDB's virtual with a stream reference (Ego_r + FableWin; R11b + R11c: vftable 0x012A7E04 slot 8, common base
//   CLocalDetailPrimitiveBase slot 8 = _purecall, sibling anchor 0x00BFB210 ?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z); was QAE_NPAV.
//   The model's `void* __vftable` word becomes the class's own vptr (the virtual declaration).
#include "engine/C3DVector.h"
class C3DBoundingBox { public: C3DVector MinCoord, MaxCoord; };             // 0x18
class C3DBoundingSphere { public: C3DVector Centre; float Radius; };        // 0x10
class CMatrix3x4 { public: float E[12]; };                                  // 0x30
struct CLocalDetailPrimitiveMesh {
    unsigned char     _pad04[4];
    C3DBoundingBox    BBox;                         // +0x08
    C3DBoundingSphere BSphere;                      // +0x20
    unsigned char     _pad30[8];
    CMatrix3x4        Matrix;                       // +0x38
    float             Scale;                        // +0x68
    virtual bool Load(CDataInputStream& stream);
};

bool CLocalDetailPrimitiveMesh::Load(CDataInputStream& stream)
{
    stream.Read(BBox);
    stream.Read(BSphere);
    stream.Read(Matrix);
    float scale;
    stream.Read(scale);
    Scale = scale;
    return true;
}