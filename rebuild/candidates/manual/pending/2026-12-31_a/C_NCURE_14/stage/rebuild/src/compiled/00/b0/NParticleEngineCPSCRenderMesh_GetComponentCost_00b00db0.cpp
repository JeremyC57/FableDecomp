// NParticleEngine::CPSCRenderMesh::GetComponentCost(CParticleSystemCost& cost, const CParticleSystem& system, float particleCount, float) -- vtable slot 20: a mesh renderer adds the mesh's triangles per particle, the (system-scaled) bounding area of the larger of its start/end render sizes, and triangles x materials to the render cost; a trail adds two polygons per particle and its scaled width x length
// Leaf: ?GetComponentCost@CPSCRenderMesh@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetSquaredMagnitude replaced by the header GetSquaredMagnitude (same computation).
// Flags: /O2 /Oy /W3
// Retail-asm: 0x00B00E47 `fld dword ptr [esp+38h]` + 0x00B00E4B `fistp dword ptr [esp+34h]` -- the engine's inline-assembly float-to-long helper (the landed FloatToLong of CPSCEmitterGeneric::GetRandomRadius 0x00B102C0), 7 sites; VC7.1 `(long)x` calls __ftol2.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B00DB0, 1177 bytes, `ret 10h` (no catalog length: extent from the retail bytes, BOUNDS_FIX.tsv).
// Name: Ego_r.pdb ?GetComponentCost@CPSCRenderMesh@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
//   (the slot-20 spelling of the landed CPSCLight/CPSCOrbit/CPSCSpline GetComponentCost and of CPSCRenderSprite 0x00AF90C0)
//   + the manifest row (CPSCRenderMesh::GetComponentCost).
// Callees: NParticleEngine::GetMeshBank() 0x00AEAAB0 (Ego_r.pdb + FableWin.pdb ?GetMeshBank@NParticleEngine@@YIABVCMeshDataBank@@XZ:
//   retail `mov eax,[0x013D2E0C]; ret`, sitting 0x20 after its setter 0x00AEAA90 `mov [0x013D2E0C],ecx`, the PDB pair
//   SetMeshBank/GetMeshBank; manifest "GFGetPreMainMemoryUsed" and labels "GetGlobal_013d2e0c" are propagated/descriptive --
//   NAME_FIXES.tsv); CMeshDataBank::PeekMeshInfo 0x00A24260, C3DMeshInfo::GetMesh 0x00A25E70, C3DMesh2::GetTriangleCount
//   0x00A89350 (landed names; manifest labels for all three are propagated), CParticleSystem::ScaleParticleDimensions(float&)
//   const 0x00AF8F80 (body in view through engine/CParticleSystem.h, as in 0x00AF90C0), operator delete 0x00BFE9BC (the CCountedPointer release).
// Layout: Ego_r.pdb CPSCRenderMesh (100 bytes; +0x34/+0x38 StartRenderSizeX/Y/Z, +0x38 bit 13 / +0x3c EndRenderSizeX/Y/Z,
//   +0x30 TrailLengthInteger, +0x44 TrailWidth bit 8); C3DMesh2 MaterialCount at retail +0x88 (PDB +0x90, retail sits 8 bytes
//   lower, as the landed GetTriangleCount); CCountedPointer from engine/CCountedPointer.h.
// Constants: 1/2047 0x0129F65C, 20.0f 0x0122F160, 1.0f 0x0122DED8, 10.0f 0x01237F0C, pi 0x0128F604, 1/1023 0x0129EF84,
//   0.001f 0x01266300, 2.0f 0x0122DCDC, 0.5f 0x0122F59C, 2^32 0x0122DCB4 (read from the binary).
// Shape: the larger render size is selected by reference (`lea eax`) and held as three scalars (a C3DVector copy takes three
//   frame words); the area is particleCount * (r*r*pi) (spelled r*r*pi*count VC7.1 moves the constant last and reorders the
//   render-cost sum).
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_C3DMESH2_STATS
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_PEEKINFO
#include <math.h>
#include "engine/CCountedPointer.h"
#include "engine/C3DMesh2.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CMeshDataBank.h"
class CPersistContext;
class CEmitterDatabaseSerialiseInfo;
class CDataInputStream;
class CDataOutputStream;
#include "engine/C3DBoundingSphere.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CParticleSystem.h"
#include "engine/CPSCRenderMesh.h"
#include "engine/GFFloatToLongNear.h"

namespace NParticleEngine {
const CMeshDataBank& __fastcall GetMeshBank();       // 0x00AEAAB0

class CParticleSystemCost { public:
    float PolyCount;                        // +0x00
    float PixelCount;                       // +0x04
    float LightCount;                       // +0x08
    float RenderCost;                       // +0x0c
    float SetupCost;                        // +0x10
    float LightCost;                        // +0x14
};

static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f;
    long i = decimals;
    do
        scale *= 10.0f;
    while (--i);
    float scaled = value * scale;
    return GFFloatToLongNear(scaled) / scale;
}

static FABLE_FORCEINLINE float QuantiseRenderSize(unsigned long bits)
{
    float unit = (float)bits * (1.0f / 2047.0f);
    return RoundToDecimals(unit * 20.0f, 2);
}

void CPSCRenderMesh::GetComponentCost(CParticleSystemCost& cost, const CParticleSystem& system, float particleCount, float)
{
    if (BankIndex) {
        CCountedPointer<const C3DMesh2> mesh;
        if (GetMeshBank().PeekMeshInfo(BankIndex)->GetMesh(mesh, 0, 0)) {
            C3DVector start;
            start.X = QuantiseRenderSize(StartRenderSizeX);
            start.Y = QuantiseRenderSize(StartRenderSizeY);
            start.Z = QuantiseRenderSize(StartRenderSizeZ);
            C3DVector end;
            end.X = QuantiseRenderSize(EndRenderSizeX);
            end.Y = QuantiseRenderSize(EndRenderSizeY);
            end.Z = QuantiseRenderSize(EndRenderSizeZ);
            C3DVector size = start.GetSquaredMagnitude() > end.GetSquaredMagnitude() ? start : end;
            system.ScaleParticleDimensions(size);
            float radius = sqrtf(size.GetSquaredMagnitude());
            float polys = (float)mesh.Data->GetTriangleCount() * particleCount;
            float area = particleCount * (radius * radius * 3.14159265f);
            cost.PolyCount += polys;
            cost.PixelCount += area;
            cost.RenderCost += (float)mesh.Data->MaterialCount * polys + area;
        }
    }
    if (TrailBankIndex) {
        float unit = (float)TrailWidth * (1.0f / 1023.0f);
        float width = RoundToDecimals(unit * 10.0f, 2);
        float polys = particleCount + particleCount;
        float length = (float)TrailLengthInteger * 0.001f;
        if (length > 2.0f)
            length = 2.0f;
        length *= 0.5f;
        system.ScaleParticleDimensions(width);
        system.ScaleParticleDimensions(length);
        float area = length * width * particleCount;
        cost.PolyCount += polys;
        cost.PixelCount += area;
        cost.RenderCost += area + polys;
    }
}

} // namespace NParticleEngine
