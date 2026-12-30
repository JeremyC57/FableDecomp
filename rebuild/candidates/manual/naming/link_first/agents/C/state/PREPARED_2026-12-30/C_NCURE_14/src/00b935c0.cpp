// CEngineSceneGridCell::CEngineSceneGridCell(CEngineSceneGridCell*) -- an empty grid cell under the given parent: no primitives, two empty group-primitive handles, counts zero (the total and render mask marked valid), and a random preload-frame offset
// Leaf: ??0CEngineSceneGridCell@@AAE@PAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B935C0, length 153 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (per handle), GFROR13 @ 0x00497890 (__fastcall). Globals: the random seed
// @ 0x0143B950, the preload-frame range @ 0x0139AC68. Vtable 0x0122F598 = CEnginePrimitiveHandle (rtti-vtables.tsv).
// Layout: the PDB CEngineSceneGridCell (0x48 bytes; Parent, FirstPrimitive, BoundingBox, DrawDistance, the
// CEnginePrimitiveHandle[2] at +0x24, the counts, a five-bit flag byte at +0x44, OccludedFrames, PreloadFrames):
// engine/CEngineSceneGridCell.h. CEnginePrimitiveHandle is the landed 8-byte model (CBaseClass + CIVCountedPointer).
// Shape: the handle array is built by an inline counted loop (`dec ebp ; jne`: base call, vtable, null pointer); the five
// bit-field assignments merge into one `and 0E6h ; or 6` read-modify-write; the zero lives in ebx; the inline LCG
// (`seed * 0x24A1 + 0x24DF`, stored, then rotated by GFROR13 and stored again) is reduced modulo the range unless the
// range is 0 (the range is loaded before the call); the byte store is duplicated into both return paths.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_OCCLUSION
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR

#define FABLE_RETAIL_CENGINESCENEGRIDCELL_PARENT_CTOR
#include "engine/CEngineSceneGridCell.h"

long __fastcall GFROR13(unsigned long);   // 0x00497890

struct CRandomSeed {
    unsigned long m_seed;
    unsigned long Rand(unsigned long range)
    {
        m_seed = m_seed * 0x24a1 + 0x24df;
        m_seed = GFROR13(m_seed);
        return range ? m_seed % range : 0;
    }
};
extern CRandomSeed   g_randomSeed_0143b950;        // 0x0143B950
extern unsigned long g_preloadFrameRange_0139ac68; // 0x0139AC68

CEngineSceneGridCell::CEngineSceneGridCell(CEngineSceneGridCell* parent)
    : Parent(parent)
    , FirstPrimitive(0)
{
    BoundingBoxValid = 0;
    TotalCountValid = 1;
    RenderMaskValid = 1;
    WasRendered = 0;
    HasOcclusionResults = 0;
    LocalCount = 0;
    TotalCount = 0;
    RenderMask = 0;
    OccludedLayers = 0;
    OccludedFrames = 0;
    PreloadFrames = (unsigned char)g_randomSeed_0143b950.Rand(g_preloadFrameRange_0139ac68);
}