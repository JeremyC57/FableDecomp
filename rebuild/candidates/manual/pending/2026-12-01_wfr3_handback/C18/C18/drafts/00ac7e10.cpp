// QuadricOptimiserInternals::COptimisedPrimitive::FindFaceTextureTangents(COptimisedFace& face) -- compute the face's U and V texture tangents from its three vertices' positions and their U (then V) texture coordinates
// Leaf: ?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC7E10, length 155 bytes (padded to 160).
// Callees: QuadricOptimiserInternals::COptimisedPrimitive::FindTextureTangent(const C3DVector&, const C3DVector&, const C3DVector&,
//          float, float, float) @ 0x00AC7300 (private; C3DVector by hidden pointer), twice.
// Layout: engine/COptimisedPrimitive.h (Vertices +0x10 with the retail 12-byte CArray) and engine/QuadricOptimiserTypes.h
// (COptimisedVertex: Position +0, TextureCoord +0x18; COptimisedFace: VertexIndices +0, UTangent +0x24, VTangent +0x30).
// Shape: `this` is spilled to the frame (every callee-saved register holds a vertex/face pointer) and reloaded for
// the second call; both results go through one C3DVector temporary and are copied word by word.
// Naming (wfr3 C18, 2026-12-02): the row-local COptimisedPrimitive / COptimisedVertex / COptimisedFace / vector models replaced by
//   engine/COptimisedPrimitive.h (FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS) + engine/QuadricOptimiserTypes.h, the landed
//   0x00AC7CB0 GetFaceNormal recipe: the self is the Ego_r.pdb ?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z
//   (was the global ?FindFaceTextureTangents@COptimisedPrimitive@@QAEXAAUCOptimisedFace@@@Z) and the call binds the PDB
//   ?FindTextureTangent@COptimisedPrimitive@QuadricOptimiserInternals@@AAE?AVC3DVector@@ABV3@00MMM@Z.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

namespace QuadricOptimiserInternals {

void COptimisedPrimitive::FindFaceTextureTangents(COptimisedFace& face)
{
    COptimisedVertex& v0 = Vertices[face.VertexIndices[0]];
    COptimisedVertex& v1 = Vertices[face.VertexIndices[1]];
    COptimisedVertex& v2 = Vertices[face.VertexIndices[2]];
    face.UTangent = FindTextureTangent(v0.Position, v1.Position, v2.Position,
                                       v0.TextureCoord.X, v1.TextureCoord.X, v2.TextureCoord.X);
    face.VTangent = FindTextureTangent(v0.Position, v1.Position, v2.Position,
                                       v0.TextureCoord.Y, v1.TextureCoord.Y, v2.TextureCoord.Y);
}

}
