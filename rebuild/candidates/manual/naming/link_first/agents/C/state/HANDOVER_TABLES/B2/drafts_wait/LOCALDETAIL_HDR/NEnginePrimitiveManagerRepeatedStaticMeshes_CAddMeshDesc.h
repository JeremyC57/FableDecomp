#ifndef FABLE_ENGINE_NENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_CADDMESHDESC_H
#define FABLE_ENGINE_NENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_CADDMESHDESC_H
// NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc: what a repeated static mesh is made of. No base, no virtual function, 0x68 bytes. Members and offsets:
// Ego_r.pdb; Fable.exe has the same (0x00BF9BC0 writes them, 0x00B991D0 reads them). The constructor is the only written function in the class record of FableWin.pdb,
// source line engine_primitive_manager_repeated_meshes.hpp 51; Fable.exe has it only expanded, in 0x00BF9BC0. WindScaleFactor is the product of the two scales.
// Define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR first when the fade distance is built in place.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/C3DBoundingBox.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CEngineFadeDistance.h"
class C3DMeshInfo;
class C4DVector;
namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CSubsectionElement;
struct CAddMeshDesc {
    // FABLE_FORCEINLINE: as a plain inline function VC7.1 calls it in 0x00BF9BC0; with the keyword, or with /d2inlS300, the row has the bytes of Fable.exe.
    FABLE_FORCEINLINE CAddMeshDesc(const C3DMeshInfo* mesh_info, long object_count, C4DVector* object_matricies, C4DVector* object_offsets, const float* vector_normals,
                 const CSubsectionElement* sub_sections, const unsigned char* wind_delay_array, float wind_factor, const C3DBoundingBox& bounding_box,
                 const C3DBoundingSphere& bounding_sphere, float max_scale, const CEngineFadeDistance& fade_dist, unsigned long engine_primitive_flags,
                 long alpha_ref, float alpha_mip_bias, bool persistent, unsigned long epf_flags)
        : MeshInfo(mesh_info), MaxScale(max_scale), VectorNormals(vector_normals), ObjectCount(object_count), SubSections(sub_sections), BoundingBox(bounding_box),
          BoundingSphere(bounding_sphere), FadeDist(fade_dist), ObjectOffsets(object_offsets), ObjectMatricies(object_matricies),
          EnginePrimitiveFlags(engine_primitive_flags), AlphaRef(alpha_ref), AlphaMipBias(alpha_mip_bias), Persistent(persistent), EPFFlags(epf_flags),
          WindDelayArray(wind_delay_array), WindScaleFactor(wind_factor * max_scale) { }
    const C3DMeshInfo*        MeshInfo;                  // +0x00
    float                     MaxScale;                  // +0x04
    const float*              VectorNormals;             // +0x08
    long                      ObjectCount;               // +0x0C
    const CSubsectionElement* SubSections;               // +0x10
    C3DBoundingBox            BoundingBox;               // +0x14
    C3DBoundingSphere         BoundingSphere;            // +0x2C
    CEngineFadeDistance       FadeDist;                  // +0x3C
    C4DVector*                ObjectOffsets;             // +0x44
    C4DVector*                ObjectMatricies;           // +0x48
    unsigned long             EnginePrimitiveFlags;      // +0x4C
    long                      AlphaRef;                  // +0x50
    float                     AlphaMipBias;              // +0x54
    bool                      Persistent;                // +0x58
    unsigned long             EPFFlags;                  // +0x5C
    const unsigned char*      WindDelayArray;            // +0x60
    float                     WindScaleFactor;           // +0x64
};
}
FABLE_STATIC_ASSERT(sizeof(NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc) == 0x68);
#endif // FABLE_ENGINE_NENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_CADDMESHDESC_H
