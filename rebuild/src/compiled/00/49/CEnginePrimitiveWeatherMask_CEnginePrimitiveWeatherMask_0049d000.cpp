// CEnginePrimitiveWeatherMask::CEnginePrimitiveWeatherMask(const C3DBoundingSphere&, const C3DBoundingBox&, const CMatrix3x4&, float, unsigned long, EEngineInterpolationSet) -- primitive type 0x1f: bounding sphere and box, inverse transform, scale and flags
// Leaf: ??0CEnginePrimitiveWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix3x4@@MKW4EEngineInterpolationSet@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049D000, length 127 bytes. No callees.
// Signature from Ego_r.pdb: ??0CEnginePrimitiveWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix3x4@@MKW4EEngineInterpolationSet@@@Z
// (6 stack words, `ret 18h`). Layout = PDB CEnginePrimitiveWeatherMask (0x6c): CEnginePrimitive base
// {Type +0, InterpolationSet +4, ThemeChannelDesc +8}, BSphere +0xc, BBox +0x1c, InvTransform +0x34,
// Scale +0x64, Flags +0x68.
// Shape: base inline constructor (interpolation set argument, type immediate, zero channel bytes); the sphere and
// the box are copied memberwise (C3DVector members with a user copy constructor: one register per dword),
// while the 0x30-byte matrix is a plain POD of floats whose implicit copy is a `rep movsd` block of 12 dwords.

// C32X k1 respell (2026-12-12): the last parameter is the PDB's EEngineInterpolationSet (the landed `long` mangled ...MKJ@Z,
//   Ego_r / FableWin mangle ...MKW4EEngineInterpolationSet@@@Z); the class, base and members come from the shared
//   engine/CEnginePrimitiveWeatherMask.h (the header the Codex row 0x004A1CB0 CWorld::PreparePrimitivesForEngine uses), so the
//   caller and this owner share one spelling. Body as the header's inline twin (FABLE_RETAIL_WORLD_PREPARE_PRIMITIVES_PASS32), out of line here.
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR                  // the public 3-argument base ctor (type, unused 64-bit id, set)
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CEnginePrimitiveWeatherMask.h"
#include "engine/EEnginePrimitiveType.h"

CEnginePrimitiveWeatherMask::CEnginePrimitiveWeatherMask(const C3DBoundingSphere& bsphere, const C3DBoundingBox& bbox,
                                                         const CMatrix3x4& inv_transform, float scale,
                                                         unsigned long flags, EEngineInterpolationSet interpolation_set)
    : CEnginePrimitive(ENGINE_PRIMITIVE_WEATHER_MASK, 0, interpolation_set)
    , BSphere(bsphere)
    , BBox(bbox)
    , InvTransform(inv_transform)
    , Scale(scale)
    , Flags(flags)
{
}
