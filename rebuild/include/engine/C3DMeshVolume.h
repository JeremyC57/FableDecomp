#ifndef FABLE_ENGINE_C3DMESHVOLUME_H
#define FABLE_ENGINE_C3DMESHVOLUME_H
// New header (chunk 2005, row 0x00A12EE0): Ego_r.pdb C3DMeshVolume (12 bytes: Name CCharString +0, ConvexVolume
// CCountedPointer<CContainmentVolume> +4) with FableWin.pdb's inline ?GetConvexVolume@C3DMeshVolume@@QBEPBVCContainmentVolume@@XZ
// (retail reads the counted pointer's Data at +4 of the value, 0x00A12F1A). Class key V (both PDBs' mangled names).
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CContainmentVolume;
class C3DMeshVolume {
public:
#ifdef FABLE_RETAIL_C3DMESHVOLUME_CHUNKCTOR
    C3DMeshVolume();
    C3DMeshVolume(const class C3DMeshFileConvexVolumeChunk&, class CMovableResourceMemoryPool*);
#endif
#ifdef FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
    CCharString GetName() const { return Name; }
#endif
#ifdef FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
    bool IsContainingPoint(const class C3DVector& point) const;
#endif
#ifdef FABLE_RETAIL_C3DMESHVOLUME_SPHERETESTS
    // Opt-in (LF3 link-first, 2026-12-19, rows 0x00A2E700 / 0x00A2E730): Ego_r.pdb + FableWin.pdb public const forwarders to the convex
    // volume (retail `mov ecx,[ecx+4] ; jmp` into CContainmentVolume 0x00A75340 / 0x00A754A0). Declarations only.
    float PeekRoughProportionOfSphereContained(const class C3DVector& centre, float radius) const;   // 0x00A2E700
    bool IsContainingPartOfSphere(const class C3DVector& centre, float radius) const;                // 0x00A2E730
#endif
    const CContainmentVolume* GetConvexVolume() const { return ConvexVolume.Get(); }
#ifdef FABLE_RETAIL_C3DMESHVOLUME_ASSIGN
    // Opt-in (row 0x00A32960): the copy assignment, compiler-generated in both PDBs (compgen=1), written out so that the home emits it.
    C3DMeshVolume& operator=(const C3DMeshVolume& other) { Name = other.Name; ConvexVolume = other.ConvexVolume; return *this; }
#endif
private:
    CCharString                         Name;           // +0x00
    CCountedPointer<CContainmentVolume> ConvexVolume;   // +0x04
};
#endif
