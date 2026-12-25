// CEnginePrimitiveManagerRepeatedStaticMeshes::ClipSubSections(const CSubsectionElement* element, unsigned long clipFlags, float range, bool inside, CClipListElement*& out) -- walk the four sub-sections of a repeated-mesh quadtree node: reject those outside the camera range sphere, clip the rest against the frustum planes still open, and emit a clip-list entry for each visible leaf or recurse into its children
// Leaf: ?ClipSubSections@CEnginePrimitiveManagerRepeatedStaticMeshes@@AAEXPBUCSubsectionElement@NEnginePrimitiveManagerRepeatedStaticMeshes@@KM_NAAPAUCClipListElement@1@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B99710, length 336 bytes (body 0x14f), `ret 14h`.
// PDB: ?ClipSubSections@CEnginePrimitiveManagerRepeatedStaticMeshes@@AAEXPBUCSubsectionElement@NEnginePrimitiveManagerRepeatedStaticMeshes@@KM_NAAPAUCClipListElement@1@@Z.
// Callees: CEngineCamera::ClipSphere(const C3DVector&, float, unsigned long&) @ 0x00B30480 (camera global @ 0x01436EA0,
//   position +0x54), itself.
// Layout: CSubsectionElement (0x50 bytes, structure-of-arrays over the four children): X[4] +0, Y[4] +0x10, Z[4] +0x20,
//   Radius[4] +0x30, Count[4] (bytes) +0x40, Data[4] +0x44, Child[4] +0x48 (element offset to the child node); the 2-byte
//   CClipListElement {Data, Count}. Local model (names descriptive).
// Shape: the centre is copied into a local C3DVector; the camera distance is the Z,Y,X sum of squares on the x87 stack and
//   compared with (radius + range)^2 / (range - radius)^2; the plane flags live in the dead `out` slot.
#include "engine/C3DVector.h"

class CEngineCamera {
public:
    unsigned char _pad00[0x54];
    C3DVector     WorldPosition;                    // +0x54
    // NF386 (2026-11-24): ?ClipSphere@CEngineCamera@@QBE_NABVC3DVector@@MPAK@Z (Ego_r.pdb + FableWin.pdb; landed self 0x00B30480):
    // const, returns bool (unused here), the flags by pointer (the same pushed address).
    bool ClipSphere(const C3DVector& centre, float radius, unsigned long* flags) const;   // 0x00B30480
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }              // 0x01436EA0

namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CSubsectionElement {
    float         X[4];                             // +0x00
    float         Y[4];                             // +0x10
    float         Z[4];                             // +0x20
    float         Radius[4];                        // +0x30
    unsigned char Count[4];                         // +0x40
    unsigned char Data[4];                          // +0x44
    unsigned char Child[4];                         // +0x48
    unsigned char _pad4c[4];
};
}
using namespace NEnginePrimitiveManagerRepeatedStaticMeshes;

class CEnginePrimitiveManagerRepeatedStaticMeshes {
    struct CClipListElement {
        unsigned char Data;
        unsigned char Count;
    };
public:
private:
    void ClipSubSections(const CSubsectionElement* element, unsigned long clipFlags, float range, bool inside, CClipListElement*& out);
};

void CEnginePrimitiveManagerRepeatedStaticMeshes::ClipSubSections(const CSubsectionElement* element, unsigned long clipFlags, float range,
                                                                  bool inside, CClipListElement*& out)
{
    for (long i = 0; i < 4; ++i) {
        if (!element->Count[i])
            continue;
        unsigned long flags = clipFlags;
        bool childInside = inside;
        C3DVector centre;
        centre.X = element->X[i];
        centre.Y = element->Y[i];
        centre.Z = element->Z[i];
        float radius = element->Radius[i];
        if (!childInside) {
            float dx = centre.X - NEngineInternal::GPCamera->WorldPosition.X;
            float dy = centre.Y - NEngineInternal::GPCamera->WorldPosition.Y;
            float dz = centre.Z - NEngineInternal::GPCamera->WorldPosition.Z;
            float distanceSq = dx * dx + dy * dy + dz * dz;
            float outer = radius + range;
            if (distanceSq > outer * outer)
                continue;
            float inner = range - radius;
            if (distanceSq < inner * inner)
                childInside = true;
        }
        if ((flags & 0x3c) != 0x3c)
            NEngineInternal::GPCamera->ClipSphere(centre, radius, &flags);
        if (flags & 0x40)
            continue;
        flags = 0;
        if (element->Child[i] == 0) {
            out->Data = element->Data[i];
            out[0].Count = element->Count[i];
            ++out;
        }
        else
            ClipSubSections(element + element->Child[i], flags, range, childInside, out);
    }
}
